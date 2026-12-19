#!/usr/bin/env bash
# Build every CBMC variant that run_bench.py uses, from pinned commits, under one directory, and write an env file
# that points run_bench.py at them. Instructions: REPRODUCING.md.
#
#   test/cbmc/bench/build_variants.sh                          # everything, under ~/cbmc-repro
#   ROOT=/data/cbmc-repro JOBS=4 test/cbmc/bench/build_variants.sh fork lazy proto-cad
#   test/cbmc/bench/build_variants.sh --checkout-only          # trees only, no builds
#   test/cbmc/bench/build_variants.sh --list                   # the table below
#   source ~/cbmc-repro/bench-env.sh && test/cbmc/bench/run_bench.py --list-configs
#
# Variant       tree under $ROOT           commit                                     build dir             configurations
# fork          cbmc                       9cfe6859de feat/dyadic-mra-refinement      build                 A R B C C1 C2 E0
# fork-cad      cbmc                       (same tree)                                bench-cadical/build   Af-cad R-cad B-cad C-cad C1-cad C2-cad
# lazy          cbmc-lazy-congruence       b9dcf50190 bench/dyadic-lazy-congruence    build                 D D0 E P Du Pu
# lazy-cad      cbmc-lazy-congruence       (same tree)                                bench-cadical/build   D-cad
# upstream-cad  cbmc-upstream              820ff0f555 diffblue tag cbmc-6.11.0        bench-cadical/build   Au A-cad
# proto-cad     cbmc-refine-congruence     $PROTO_REV, default 26410a4c15 (v5)        bench-cadical/build   Ru Ruc Ruc-cad Rucn Rucs Ap As
#                                          bench/refine-congruence                                          Ax Ap-cad Ax-cad Bzb Bzbn Cvb Msb Z3b
# smt2fix       cbmc-smt2-fpa-struct       df98409328 bench/smt2-fpa-struct           build                 Bz Cv Ms Msa Z3
# bitwuzla      bitwuzla                   tag 0.11.1, via solvers/build_bitwuzla.sh (BASE=$ROOT)           Bzb Bzbn Bz
#
# A0 is the distribution's cbmc 6.6.0 (/usr/bin/cbmc); it is not built here. The same package's goto-cc builds the
# goto programs that every configuration analyses.
#
# Every cbmc build: CMake, Ninja, CMAKE_BUILD_TYPE=Release, WITH_JBMC=OFF, ccache if installed; sat_impl=minisat2
# in build/ and "minisat2;cadical" in bench-cadical/build/, as on the machine the results come from. The first
# configure of a tree downloads MiniSat 2.2.1 (and CaDiCaL 3.0.0) from the network.
#
# The trees are git worktrees of one clone of the fork ($ROOT/cbmc). A tree that exists already must be at its
# pinned commit with no changes to tracked files, otherwise the script stops. It never deletes anything.
#
# Prototype versions (PROTO_REV), all on bench/refine-congruence of the fork:
#   v1 c4fa41a5fd  v2 54cba3cc5a  v3 9d45cf5ea3  v4 83b5d558c2  v5 26410a4c15  v6 17c7683b58
# The default is v5 because every reference result with --share-float-ops (Ax, Ax-cad) and the Ruc-cad results came
# from v5, and v5 is the version proposed upstream. The flags that later versions add are off by default, so the
# configurations without them (Ru, Ruc, Ap, Bzb, ...) run the same code on v1-v6. As needs v4 (from v5 on,
# --share-float-ops also shares typecasts and integer operations: that is Ax). v6 also matches commutative operands
# (a*b and b*a); the experiments found no difference on the benchmarks. The branch head adds regression tests only.
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT=${ROOT:-$HOME/cbmc-repro}
JOBS=${JOBS:-$(nproc)}
FORK_URL=${FORK_URL:-https://github.com/meowFlute/cbmc.git}
UPSTREAM_URL=${UPSTREAM_URL:-https://github.com/diffblue/cbmc.git}
FORK_REV=${FORK_REV:-9cfe6859de17d72466f753657d456407da985362}
LAZY_REV=${LAZY_REV:-b9dcf501902e7d3e0f5f665e92fc61f0857a758e}
PROTO_REV=${PROTO_REV:-26410a4c151c4797b3ec330264b28d5e0735f3cb}
SMT2_REV=${SMT2_REV:-df98409328867d60c3ab95ab452d65a864d73f49}
UPSTREAM_TAG=${UPSTREAM_TAG:-cbmc-6.11.0}
UPSTREAM_REV=${UPSTREAM_REV:-820ff0f555b43fb78e0cd9332e498461bd14244b}
ALL="fork fork-cad lazy lazy-cad upstream-cad proto-cad smt2fix bitwuzla"

log() { printf '[build_variants %s] %s\n' "$(date +%H:%M:%S)" "$*"; }
die() { log "error: $*"; exit 1; }

CHECKOUT_ONLY=0
args=()
for a in "$@"; do
  case $a in
    --checkout-only) CHECKOUT_ONLY=1 ;;
    --list) sed -n '/^# Variant/,/^# bitwuzla/p' "${BASH_SOURCE[0]}" | sed 's/^# //'; exit 0 ;;
    -h|--help) sed -n '2,/^set -euo/p' "${BASH_SOURCE[0]}" | sed '$d; s/^# \{0,1\}//'; exit 0 ;;
    -*) die "unknown option $a" ;;
    *) [[ " $ALL " == *" $a "* ]] || die "unknown variant $a (one of: $ALL)"; args+=("$a") ;;
  esac
done
WANT=" ${args[*]:-$ALL} "
want() { [[ $WANT == *" $1 "* ]]; }

mkdir -p "$ROOT"
G=(git -C "$ROOT/cbmc")

# --- sources ------------------------------------------------------------------------------------------------
if [ ! -d "$ROOT/cbmc/.git" ]; then
  log "clone $FORK_URL"
  git clone -q --no-checkout "$FORK_URL" "$ROOT/cbmc"
fi
have() { "${G[@]}" rev-parse -q --verify "$1^{commit}" > /dev/null; }
for rev in "$FORK_REV" "$LAZY_REV" "$PROTO_REV" "$SMT2_REV"; do
  have "$rev" || "${G[@]}" fetch -q "$FORK_URL" || true
  have "$rev" || die "commit $rev is not in $FORK_URL"
done
if want upstream-cad; then
  have "refs/tags/$UPSTREAM_TAG" || "${G[@]}" fetch -q "$UPSTREAM_URL" "refs/tags/$UPSTREAM_TAG:refs/tags/$UPSTREAM_TAG"
  [ "$("${G[@]}" rev-parse "refs/tags/$UPSTREAM_TAG^{commit}")" = "$UPSTREAM_REV" ] ||
    die "tag $UPSTREAM_TAG is not $UPSTREAM_REV"
fi

# tree <dir> <commit>: check out <commit> in <dir>, or check that <dir> already has it
tree() {
  local dir=$1 rev=$2
  rev=$("${G[@]}" rev-parse "$rev^{commit}")
  if [ "$dir" = "$ROOT/cbmc" ] && [ ! -e "$dir/CMakeLists.txt" ]; then
    "${G[@]}" checkout -q --detach "$rev"  # first use of the clone (made with --no-checkout)
  elif [ "$dir" != "$ROOT/cbmc" ] && [ ! -e "$dir" ]; then
    "${G[@]}" worktree add -q --detach "$dir" "$rev"
  fi
  [ "$(git -C "$dir" rev-parse HEAD)" = "$rev" ] || die "$dir is not at $rev"
  [ -z "$(git -C "$dir" status --porcelain --untracked-files=no)" ] || die "$dir has changes to tracked files"
  log "tree $dir at $(git -C "$dir" rev-parse --short=10 HEAD)"
}

# build <tree> <build dir> <sat_impl>
build() {
  local src=$1 bdir=$1/$2 sat=$3 launcher=()
  command -v ccache > /dev/null && launcher=(-DCMAKE_CXX_COMPILER_LAUNCHER=ccache)
  mkdir -p "$bdir"
  if [ ! -f "$bdir/build.ninja" ]; then
    log "configure $bdir (sat_impl=$sat)"
    cmake -S "$src" -B "$bdir" -G Ninja -DCMAKE_BUILD_TYPE=Release -DWITH_JBMC=OFF "-Dsat_impl=$sat" "${launcher[@]}" \
      > "$bdir/configure.log" 2>&1 || { tail -n 30 "$bdir/configure.log"; die "configure failed: $bdir/configure.log"; }
  fi
  log "build $bdir (ninja -j$JOBS cbmc)"
  ninja -C "$bdir" -j"$JOBS" cbmc > "$bdir/build.log" 2>&1 || { tail -n 30 "$bdir/build.log"; die "build failed: $bdir/build.log"; }
  log "built $bdir/bin/cbmc: $("$bdir/bin/cbmc" --version)"
}

want fork || want fork-cad         && tree "$ROOT/cbmc" "$FORK_REV"
want lazy || want lazy-cad         && tree "$ROOT/cbmc-lazy-congruence" "$LAZY_REV"
want upstream-cad                  && tree "$ROOT/cbmc-upstream" "$UPSTREAM_REV"
want proto-cad                     && tree "$ROOT/cbmc-refine-congruence" "$PROTO_REV"
want smt2fix                       && tree "$ROOT/cbmc-smt2-fpa-struct" "$SMT2_REV"

cat > "$ROOT/bench-env.sh" <<EOF
# Written by test/cbmc/bench/build_variants.sh: source it before test/cbmc/bench/run_bench.py.
export CBMC_FORK=$ROOT/cbmc/build/bin/cbmc
export CBMC_FORK_CADICAL=$ROOT/cbmc/bench-cadical/build/bin/cbmc
export CBMC_PATCHED=$ROOT/cbmc-lazy-congruence/build/bin/cbmc
export CBMC_PATCHED_CADICAL=$ROOT/cbmc-lazy-congruence/bench-cadical/build/bin/cbmc
export CBMC_UPSTREAM_CADICAL=$ROOT/cbmc-upstream/bench-cadical/build/bin/cbmc
export CBMC_REFCONG=$ROOT/cbmc-refine-congruence/bench-cadical/build/bin/cbmc
export CBMC_SMT2FIX=$ROOT/cbmc-smt2-fpa-struct/build/bin/cbmc
export BITWUZLA=$ROOT/bitwuzla/build/src/main/bitwuzla
EOF
log "wrote $ROOT/bench-env.sh"
[ "$CHECKOUT_ONLY" = 1 ] && { log "checkout only: no builds"; exit 0; }

# --- builds ---------------------------------------------------------------------------------------------------
want fork         && build "$ROOT/cbmc" build minisat2
want fork-cad     && build "$ROOT/cbmc" bench-cadical/build "minisat2;cadical"
want lazy         && build "$ROOT/cbmc-lazy-congruence" build minisat2
want lazy-cad     && build "$ROOT/cbmc-lazy-congruence" bench-cadical/build "minisat2;cadical"
want upstream-cad && build "$ROOT/cbmc-upstream" bench-cadical/build "minisat2;cadical"
want proto-cad    && build "$ROOT/cbmc-refine-congruence" bench-cadical/build "minisat2;cadical"
want smt2fix      && build "$ROOT/cbmc-smt2-fpa-struct" build minisat2
want bitwuzla     && BASE=$ROOT JOBS=$JOBS "$HERE/solvers/build_bitwuzla.sh"
log "done; next: source $ROOT/bench-env.sh && $HERE/run_bench.py --list-configs"
