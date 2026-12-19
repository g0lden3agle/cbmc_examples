#!/usr/bin/env bash
# E1 (overnight 2026-12-18): Ruc with CaDiCaL 3.0.0 on the 10 UAV proofs, default harness.
# Question: with the same SAT solver as D-cad (9/10), how close does upstream + congruence get?
R=$HOME/cbmc-dyadic-upstream/results/ruc-cadical
set -u
UP=$HOME/cbmc-dyadic-upstream
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"   # /tmp is a RAM tmpfs; SMT runs write big files
B=$HOME/cbmc_examples/test/cbmc/bench; cd "$B"
PROTO=$HOME/cbmc-bench/refine-congruence
echo "start $(date "+%F %H:%M") cbmc_examples $(git rev-parse --short HEAD), prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12)"
# smoke: the refinement loop must report CaDiCaL (it takes --sat-solver via get_sat_solver)
printf 'int main(){unsigned a; __CPROVER_assume(a<10u); __CPROVER_assert(a*a<100u,"sq"); return 0;}\n' > "$R/smoke.c"
timeout 120 $PROTO/bench-cadical/build/bin/cbmc --refine-arithmetic --refine-congruence --sat-solver cadical "$R/smoke.c" > "$R/smoke.log" 2>&1
grep -E 'refinement loop with|^VERIFICATION' "$R/smoke.log"
grep -q 'refinement loop with CaDiCaL' "$R/smoke.log" || { echo "SMOKE FAILED: not CaDiCaL"; exit 1; }
./run_bench.py -c Ruc-cad -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 --no-goto \
  -o "$R/results.json" --markdown "$R/results.md" --logdir "$R/logs"
echo "end $(date '+%F %H:%M')"
