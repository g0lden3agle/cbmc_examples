#!/bin/bash
# X1b benchmark queue (orchestrator). Binary: x1b snapshot (763a09cbf3).
set -u
cd "$(dirname "$0")/.."
export CBMC_EXP=$HOME/cbmc-bench/exp-bins/x1b/cbmc TMPDIR=$HOME/cbmc-bench/tmp-exp
R=experiments/results/x1b-lazy-commutative; mkdir -p $R
echo "== invariance $(date +%T)"
./run_bench.py -c XD -p uav_04_washout_block,uav_10_step_modes -t 300 -j 1 -m 2000 -o $R/invariance.json --markdown $R/invariance.md --logdir $R/invariance-logs
echo "== micro $(date +%T)"
theory/run_micro.py -d ~/cbmc-bench/exp-bins/x1b-tests/basis_experiments -k 'lazy_comm_int,lazy_comm_int_mutant,lazy_comm_float,lazy_comm_float_mutant,lazy_comm_q31' -c XD,XD-comm,Bzb -t 120 -j 2 -o $R/micro
echo "== foc9 $(date +%T)"
./run_bench.py --foc-real-arith -c XD-comm -p foc_11a_step_invpark,foc_14_step_vlim,foc_12c_step_qloop,foc_11_step_invpark_clarke,foc_10d_step_clarke,foc_10f_step_park,foc_04_filters,foc_10_step_modes,foc_10b_step_idq -t 300 -j 2 -m 2000 -o $R/foc9-real.json --markdown $R/foc9-real.md --logdir $R/foc9-logs
echo "== smoke $(date +%T)"
./run_bench.py -c XD-comm -p uav_04_washout_block,uav_10_step_modes -t 300 -j 1 -m 2000 -o $R/smoke.json --markdown $R/smoke.md --logdir $R/smoke-logs
echo "== done $(date +%T)"
