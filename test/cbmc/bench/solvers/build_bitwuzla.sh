#!/usr/bin/env bash
# Build Bitwuzla (release, CaDiCaL backend) without touching the system:
# meson from a release checkout, static GMP and MPFR in a private prefix.
#
#   solvers/build_bitwuzla.sh            # JOBS=1, nice 19 (safe while benchmarks run)
#   JOBS=3 solvers/build_bitwuzla.sh     # faster when the machine is idle
#   BASE=/some/dir solvers/build_bitwuzla.sh   # anywhere else; then export BITWUZLA=$BASE/bitwuzla/build/src/main/bitwuzla
#
# Pinned to what the benchmark results used (2026-12-17): Bitwuzla 0.11.1 (commit b57d38998d), meson 1.12.1,
# GMP 6.3.0 and MPFR 4.2.2 (tarballs checked against the SHA-256 sums below).
#
# Result: ~/cbmc-bench/bitwuzla/build/src/main/bitwuzla
# Layout (all under ~/cbmc-bench):
#   meson-src/            meson release checkout, wrapper in bitwuzla-tools/bin/meson
#   bitwuzla/             Bitwuzla source (tag $BZ_TAG)
#   bitwuzla-deps/        dl/<pkg>/ tarballs, src/, prefix/ (static GMP, MPFR)
set -euo pipefail

BASE=${BASE:-$HOME/cbmc-bench}
JOBS=${JOBS:-1}
BZ_TAG=${BZ_TAG:-0.11.1}
GMP_VER=${GMP_VER:-6.3.0}
MPFR_VER=${MPFR_VER:-4.2.2}
MESON_TAG=${MESON_TAG:-1.12.1}
GMP_SHA256=${GMP_SHA256:-a3c2b80201b89e68616f4ad30bc66aee4927c3ce50e33929ca819d5c43538898}
MPFR_SHA256=${MPFR_SHA256:-b67ba0383ef7e8a8563734e2e889ef5ec3c3b898a01d00fa0a6869ad81c6ce01}
DEPS=$BASE/bitwuzla-deps
PREFIX=$DEPS/prefix
NICE="nice -n 19"

log() { printf '[build_bitwuzla %s] %s\n' "$(date +%H:%M:%S)" "$*"; }

# meson (pure Python; no pip/venv needed)
if [ ! -x "$BASE/bitwuzla-tools/bin/meson" ]; then
  git clone -q --depth 1 --branch "$MESON_TAG" https://github.com/mesonbuild/meson.git "$BASE/meson-src"
  mkdir -p "$BASE/bitwuzla-tools/bin"
  printf '#!/bin/sh\nexec python3 %s/meson-src/meson.py "$@"\n' "$BASE" > "$BASE/bitwuzla-tools/bin/meson"
  chmod +x "$BASE/bitwuzla-tools/bin/meson"
fi
export PATH=$BASE/bitwuzla-tools/bin:$PATH
log "meson $(meson --version)"

# GMP and MPFR: static, PIC, private prefix. Each tarball in its own directory.
# -std=gnu17: GMP 6.3.0's configure probes use K&R-style declarations that
# GCC 15's default C23 rejects ("could not find a working compiler").
fetch_build() {  # name version sha256 url-dir marker-lib extra-configure-args...
  local name=$1 ver=$2 sha=$3 urldir=$4 marker=$5; shift 5
  if [ -f "$PREFIX/lib/$marker" ]; then log "$name already built"; return; fi
  mkdir -p "$DEPS/dl/$name" "$DEPS/src"
  local tar=$DEPS/dl/$name/$name-$ver.tar.xz
  [ -f "$tar" ] || curl -fsSL -o "$tar" "$urldir/$name-$ver.tar.xz"
  echo "$sha  $tar" | sha256sum -c --quiet - || { log "$name $ver: SHA-256 mismatch"; exit 1; }
  log "$name $ver sha256 $sha"
  rm -rf "$DEPS/src/$name-$ver"
  tar -C "$DEPS/src" -xf "$tar"
  ( cd "$DEPS/src/$name-$ver" \
    && CFLAGS="-O2 -std=gnu17" CXXFLAGS="-O2" $NICE ./configure -q --prefix="$PREFIX" --disable-shared --enable-static --with-pic "$@" \
    && $NICE make -s -j"$JOBS" && make -s install ) > "$DEPS/$name.build.log" 2>&1
  log "$name built"
}
# GMP with --enable-cxx: Bitwuzla includes gmpxx.h (C++ interface).
fetch_build gmp "$GMP_VER" "$GMP_SHA256" https://ftp.gnu.org/gnu/gmp libgmpxx.a --enable-cxx
fetch_build mpfr "$MPFR_VER" "$MPFR_SHA256" https://ftp.gnu.org/gnu/mpfr libmpfr.a --with-gmp="$PREFIX"

# Bitwuzla
if [ ! -d "$BASE/bitwuzla" ]; then
  git clone -q --depth 1 --branch "$BZ_TAG" https://github.com/bitwuzla/bitwuzla.git "$BASE/bitwuzla"
fi
cd "$BASE/bitwuzla"
export PKG_CONFIG_PATH=$PREFIX/lib/pkgconfig
if [ ! -f build/build.ninja ]; then
  log "configure"
  ./configure.py release --static --no-testing --no-python
fi
log "build (-j$JOBS, nice 19)"
cd build && $NICE ninja -j"$JOBS" > "$DEPS/bitwuzla.build.log" 2>&1 || { tail -30 "$DEPS/bitwuzla.build.log"; exit 1; }
BIN=$BASE/bitwuzla/build/src/main/bitwuzla
log "done: $BIN ($("$BIN" --version))"
