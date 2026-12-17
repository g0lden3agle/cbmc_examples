#!/usr/bin/env bash
# Build CaDiCaL-capable cbmc binaries for the UAV solver benchmark, then run the
# CaDiCaL configurations and add them to test/cbmc/bench/results.{json,md}.
#
# Every build uses sat_impl="minisat2;cadical": MiniSat stays the default
# backend (so the binary also reproduces the MiniSat numbers), and
# `--sat-solver cadical` selects CaDiCaL at run time. Each tree is built in
# <tree>/bench-cadical/build (cbmc's .gitignore ignores any build/ directory,
# so the trees' git status stays clean); existing build/ directories are not
# touched. The same relative layout in every tree lets ccache share objects
# between the three builds.
#
#   upstream  diffblue/cbmc release cbmc-6.11.0                -> configs Au, A-cad
#   fork      the dyadic fork                                    -> Af-cad, B-cad, C-cad, C1-cad, C2-cad, R-cad
#   patched   fork + test/cbmc/bench/patches/dyadic-lazy-congruence.patch -> D-cad
#
# Usage:
#   test/cbmc/bench/build_cadical.sh                # build all three, then benchmark
#   test/cbmc/bench/build_cadical.sh --build-only
#   test/cbmc/bench/build_cadical.sh --bench-only   # binaries already built
#
# Environment (defaults in brackets):
#   FORK_SRC      [~/cbmc]                    fork checkout (built at whatever it has checked out)
#   PATCHED_SRC   [~/cbmc-lazy-congruence]    created from FORK_SRC + the patch if missing
#   UPSTREAM_SRC  [~/cbmc-bench/upstream]     created from FORK_SRC if missing
#   FORK_REV      [9cfe6859de]                base of the patched tree (the fork HEAD the patch was made on)
#   UPSTREAM_REV  [cbmc-6.11.0]               latest diffblue/cbmc release: a tag, or any commit
#                                             already in FORK_SRC (diffblue's master branch stopped
#                                             in 2017; develop is unreleased)
#   UPSTREAM_URL  [https://github.com/diffblue/cbmc]  where UPSTREAM_REV is fetched from
#   JOBS          [3]                         ninja -j
#   BENCH_CONFIGS [Au,A-cad,B-cad,C-cad,C1-cad,C2-cad,D-cad]
#   BENCH_TIMEOUT [900]   BENCH_JOBS [3]   BENCH_MEM_MB [2200]   BENCH_PROOFS [uav_*]
#
# The first configure downloads CaDiCaL 3.0.0 (and MiniSat) from the network.
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
FORK_SRC="${FORK_SRC:-$HOME/cbmc}"
PATCHED_SRC="${PATCHED_SRC:-$HOME/cbmc-lazy-congruence}"
UPSTREAM_SRC="${UPSTREAM_SRC:-$HOME/cbmc-bench/upstream}"
FORK_REV="${FORK_REV:-9cfe6859de}"
UPSTREAM_REV="${UPSTREAM_REV:-cbmc-6.11.0}"
UPSTREAM_URL="${UPSTREAM_URL:-https://github.com/diffblue/cbmc}"
JOBS="${JOBS:-3}"
PATCH="$HERE/patches/dyadic-lazy-congruence.patch"

build=1
bench=1
case "${1:-}" in
  --build-only) bench=0 ;;
  --bench-only) build=0 ;;
  "") ;;
  *) echo "usage: $0 [--build-only|--bench-only]" >&2; exit 2 ;;
esac

log() { printf '\n==> %s\n' "$*"; }

prepare_trees() {
  if [ ! -d "$PATCHED_SRC/.git" ]; then
    log "creating $PATCHED_SRC from $FORK_SRC @ $FORK_REV + $(basename "$PATCH")"
    git clone --quiet "$FORK_SRC" "$PATCHED_SRC"
    git -C "$PATCHED_SRC" checkout --quiet -b exp/dyadic-lazy-congruence "$FORK_REV"
    git -C "$PATCHED_SRC" apply "$PATCH"
  fi
  if [ ! -d "$UPSTREAM_SRC/.git" ]; then
    # clone the fork locally (shares most objects), then fetch only what the release adds
    log "creating $UPSTREAM_SRC from $FORK_SRC + $UPSTREAM_URL $UPSTREAM_REV"
    mkdir -p "$(dirname "$UPSTREAM_SRC")"
    git clone --quiet "$FORK_SRC" "$UPSTREAM_SRC"
  fi
  if ! git -C "$UPSTREAM_SRC" rev-parse -q --verify "$UPSTREAM_REV^{commit}" >/dev/null; then
    log "fetching $UPSTREAM_REV from $UPSTREAM_URL"
    git -C "$UPSTREAM_SRC" fetch --quiet "$UPSTREAM_URL" "+refs/tags/$UPSTREAM_REV:refs/tags/$UPSTREAM_REV"
  fi
  git -C "$UPSTREAM_SRC" checkout --quiet --detach "$UPSTREAM_REV"
}

build_tree() {
  local src="$1"
  local launcher=()
  if command -v ccache >/dev/null 2>&1; then
    launcher=(-DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DCMAKE_C_COMPILER_LAUNCHER=ccache)
    # relative paths in the ccache key: identical sources hit across the three trees
    export CCACHE_BASEDIR="$src"
  fi
  local bdir="$src/bench-cadical/build"
  mkdir -p "$bdir"
  log "configuring $bdir ($(git -C "$src" log -1 --format='%h %s' | cut -c1-70))"
  cmake -S "$src" -B "$bdir" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release -DWITH_JBMC=OFF -Denable_cbmc_tests=OFF \
    -Dsat_impl="minisat2;cadical" "${launcher[@]}" > "$bdir/bench-configure.log" 2>&1 \
    || { tail -30 "$bdir/bench-configure.log"; exit 1; }
  log "building cbmc + goto-cc in $bdir (log: $bdir/bench-build.log)"
  nice -n 10 ninja -C "$bdir" -j "$JOBS" cbmc goto-cc > "$bdir/bench-build.log" 2>&1 \
    || { tail -30 "$bdir/bench-build.log"; exit 1; }
}

check_cadical() {
  local bin="$1" tmp
  tmp="$(mktemp -d)"
  printf 'int main(void){unsigned x; __CPROVER_assert(x * x != 2u, "p"); return 0;}\n' > "$tmp/t.c"
  if "$bin" --sat-solver cadical --verbosity 10 "$tmp/t.c" 2>&1 | grep -q "Solving with CaDiCaL"; then
    echo "  ok: $bin runs CaDiCaL"
  else
    echo "  FAILED: $bin --sat-solver cadical does not report CaDiCaL" >&2
    "$bin" --sat-solver cadical --verbosity 10 "$tmp/t.c" 2>&1 | grep -iE "solv|available" >&2
    rm -rf "$tmp"
    exit 1
  fi
  rm -rf "$tmp"
}

if [ "$build" = 1 ]; then
  prepare_trees
  for src in "$UPSTREAM_SRC" "$FORK_SRC" "$PATCHED_SRC"; do
    build_tree "$src"
  done
fi

export CBMC_UPSTREAM_CADICAL="$UPSTREAM_SRC/bench-cadical/build/bin/cbmc"
export CBMC_FORK_CADICAL="$FORK_SRC/bench-cadical/build/bin/cbmc"
export CBMC_PATCHED_CADICAL="$PATCHED_SRC/bench-cadical/build/bin/cbmc"

log "checking the CaDiCaL backend"
for bin in "$CBMC_UPSTREAM_CADICAL" "$CBMC_FORK_CADICAL" "$CBMC_PATCHED_CADICAL"; do
  check_cadical "$bin"
done

if [ "$bench" = 1 ]; then
  log "benchmark: adding ${BENCH_CONFIGS:-Au,A-cad,B-cad,C-cad,C1-cad,C2-cad,D-cad} to $HERE/results.json"
  "$HERE/run_bench.py" \
    -c "${BENCH_CONFIGS:-Au,A-cad,B-cad,C-cad,C1-cad,C2-cad,D-cad}" \
    -p "${BENCH_PROOFS:-uav_*}" \
    -t "${BENCH_TIMEOUT:-900}" -j "${BENCH_JOBS:-3}" -m "${BENCH_MEM_MB:-2200}" \
    --skip-existing
  log "done: $HERE/results.md"
fi
