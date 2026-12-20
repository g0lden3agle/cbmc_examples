#!/bin/bash
# X3 benchmark queue (orchestrator). Binary: x3 snapshot.
set -u
cd "$(dirname "$0")/.."
export CBMC_EXP=$HOME/cbmc-bench/exp-bins/x3/cbmc TMPDIR=$HOME/cbmc-bench/tmp-exp
R=experiments/results/x3-lsb-cells; mkdir -p $R
echo "== invariance $(date +%T)"
./run_bench.py -c XD -p uav_04_washout_block,uav_10_step_modes -t 300 -j 1 -m 2000 -o $R/invariance.json --markdown $R/invariance.md --logdir $R/invariance-logs
./run_bench.py -c XD -p uav_02_math_blocks -t 120 -j 1 -m 2000 -o $R/invariance.json --markdown $R/invariance.md --logdir $R/invariance-logs --no-goto
echo "== micro $(date +%T)"
theory/run_micro.py -d ~/cbmc-bench/exp-bins/x3-tests/basis_experiments -k 'lsb_identity,parity_product,lsb_mutant,int_q15_mult_lsb' -c XD,XD-lsb,Bzb -t 120 -j 1 -o $R/micro
echo "== blinky $(date +%T)"
./run_bench.py -c XD,XD-lsb -p blinky_04_led_inductive,blinky_05_master_inductive -t 300 -j 1 -m 2000 -o $R/blinky.json --markdown $R/blinky.md --logdir $R/blinky-logs
echo "== wait for X6 $(date +%T)"
while pgrep -f 'exp-bins/x6/unit' >/dev/null; do sleep 30; done
echo "== foc9 $(date +%T)"
./run_bench.py --foc-real-arith -c XD-lsb -p foc_10_step_modes,foc_10b_step_idq,foc_11_step_invpark_clarke,foc_04_filters,foc_10d_step_clarke,foc_10f_step_park,foc_11a_step_invpark,foc_12c_step_qloop,foc_14_step_vlim -t 300 -j 2 -m 2000 -o $R/foc9-real.json --markdown $R/foc9-real.md --logdir $R/foc9-logs
echo "== done $(date +%T)"
