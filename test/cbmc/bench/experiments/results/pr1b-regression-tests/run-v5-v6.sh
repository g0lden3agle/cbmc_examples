#!/usr/bin/env bash
# Q6 (2026-12-19): run the PR1b regression tests (regression/cbmc/share-float-ops-*, untracked in the prototype
# clone) on a v5 binary, since PR1b is v5's scope (Q3), then put the prototype back to v6 and run them again.
# Swaps the prototype's uncommitted diff with the saved patches and rebuilds cbmc (ninja -j2, nice). Always ends at
# v6, also if a step fails. Each phase's tests: the default CORE profile and the paths-lifo profile of
# regression/cbmc/CMakeLists.txt.
set -u
R=$HOME/cbmc-dyadic-upstream/results/pr1b-regression-tests
PROTO=$HOME/cbmc-bench/refine-congruence; PATCHES=$HOME/cbmc-dyadic-upstream/patches
CB=$PROTO/bench-cadical/build/bin/cbmc
H5=d57b6ecf6af6; H6=e0d9566c5c79
h() { git -C "$PROTO" diff | sha1sum | cut -c1-12; }
swap() { git -C "$PROTO" apply -R "$PATCHES/refine-congruence-prototype-v$1.patch" &&
         git -C "$PROTO" apply "$PATCHES/refine-congruence-prototype-v$2.patch"; }
build() { echo "build v$1 start $(date '+%T')"; ( cd "$PROTO" && nice -n 10 ninja -C bench-cadical/build -j2 cbmc ) > "$R/build-v$1.log" 2>&1
          local rc=$?; echo "build v$1 end $(date '+%T') rc $rc, $(grep -c 'warning:' "$R/build-v$1.log") warnings"; return $rc; }
tests() { ( cd "$PROTO/regression/cbmc" && T=$(ls -d share-float-ops-*) &&
            perl ../test.pl -e -p -c "$CB --validate-goto-model --validate-ssa-equation" -X smt-backend $T &&
            perl ../test.pl -e -p -c "$CB --paths lifo" -C -X thorough-paths -X smt-backend -X paths-lifo-expected-failure -s paths-lifo $T
          ) > "$R/tests-v$1.log" 2>&1; local rc=$?
          echo "tests v$1: rc $rc; $(grep -c '\[.*OK.*\]' "$R/tests-v$1.log") OK, $(grep -c 'FAILED' "$R/tests-v$1.log") FAILED lines (log tests-v$1.log)"
          grep -h 'operations shared' "$PROTO"/regression/cbmc/share-float-ops-*/test.out | sed 's/^/  /' > "$R/stats-v$1.txt"; }
echo "start $(date '+%F %T'); prototype diff sha1 $(h)"
[ "$(h)" = $H6 ] || { echo "not at v6 ($(h)): stop, nothing changed"; exit 1; }
if swap 6 5 && [ "$(h)" = $H5 ]; then
  echo "source at v5 ($(h))"
  build 5 && tests 5
else
  echo "swap to v5 failed (diff sha1 $(h))"
fi
# back to v6, whatever happened above
if [ "$(h)" = $H5 ]; then swap 5 6; fi
[ "$(h)" = $H6 ] || { echo "RESTORE FAILED: diff sha1 $(h), expected $H6; prototype needs a manual fix"; exit 2; }
echo "source back at v6 ($(h))"
build 6 && tests 6
"$CB" --help | grep -c 'share-float-ops' | sed 's/^/--help lines mentioning share-float-ops: /'
echo "end $(date '+%F %T'); prototype diff sha1 $(h)"
