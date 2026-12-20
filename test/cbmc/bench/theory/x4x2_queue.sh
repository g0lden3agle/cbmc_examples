#!/bin/bash
# X4 (class lemmas) and X2 (shift rule) benchmark queue (orchestrator). Binary: x2 snapshot f143e0f1de (contains X4).
set -u
cd "$(dirname "$0")/.."
export CBMC_EXP=$HOME/cbmc-bench/exp-bins/x2/cbmc TMPDIR=$HOME/cbmc-bench/tmp-exp
X=$HOME/cbmc-bench/exp-bins/x2/cbmc T=$HOME/cbmc-bench/exp-bins/x2-tests/basis_experiments
R4=experiments/results/x4-class-lemmas R2=experiments/results/x2-shiftnorm; mkdir -p $R4 $R2
echo "== invariance $(date +%T)"
./run_bench.py -c XD -p uav_04_washout_block,uav_10_step_modes -t 300 -j 1 -m 2000 -o $R2/invariance.json --markdown $R2/invariance.md --logdir $R2/invariance-logs
echo "== micro X4 $(date +%T)"
theory/run_micro.py -d $T -k 'signed_zero_mutant,inf_mutant,nan_rule' -c XD,XD-class,Bzb -t 120 -j 2 -o $R4/micro
echo "== micro X2 $(date +%T)"
theory/run_micro.py -d $T -k 'q31_neg_half,q31_neg_half_mutant,q15_rescale_regroup,shift_floor,shift_floor_mutant,shift_overflow_mutant' -c XD-poly,XD-shift,Bzb -t 120 -j 2 -o $R2/micro
echo "== EKF mutant XD-class 900 s (background) $(date +%T)"
( ulimit -v 2048000; timeout -k 10 900 ./mutant_proof.sh uav_13_step_ekf uav_attitude_ekf.c \
    'const float pred = m->h + (m->c_theta * (b->theta - lin->theta));' 'const float pred = m->h;' \
    $X --refine-dyadic --dyadic-class-lemmas > $R4/ekf_mutant.out 2>&1; echo "rc $?" >> $R4/ekf_mutant.out ) &
EKF=$!
echo "== smoke XD-class (-j1 beside EKF) $(date +%T)"
./run_bench.py -c XD-class -p uav_02_math_blocks,uav_04_washout_block,uav_10_step_modes -t 300 -j 1 -m 2000 -o $R4/smoke.json --markdown $R4/smoke.md --logdir $R4/smoke-logs
echo "== K-hit listing (60 s each, -j1) $(date +%T)"
./run_bench.py --foc-real-arith -c XD-dbg -p foc_04_filters,foc_10_step_modes,foc_10b_step_idq,foc_12c_step_qloop,foc_14_step_vlim -t 60 -j 1 -m 2000 -o $R2/khits.json --markdown $R2/khits.md --logdir $R2/khits-logs
wait $EKF; echo "== EKF done $(date +%T)"; tail -8 $R4/ekf_mutant.out
echo "== X2 unit cones $(date +%T)"
./run_bench.py --foc-real-arith -c XD,XD-shift,XD-comm -p foc_02g_q31_mul,foc_02h_q31_gain,foc_02j_q31_phase,foc_03_pi_block -t 300 -j 2 -m 2000 -o $R2/units.json --markdown $R2/units.md --logdir $R2/units-logs
echo "== X2 foc9 $(date +%T)"
./run_bench.py --foc-real-arith -c XD-shift -p foc_04_filters,foc_10_step_modes,foc_10b_step_idq,foc_10d_step_clarke,foc_10f_step_park,foc_11_step_invpark_clarke,foc_11a_step_invpark,foc_12c_step_qloop,foc_14_step_vlim -t 300 -j 2 -m 2000 -o $R2/foc9-real.json --markdown $R2/foc9-real.md --logdir $R2/foc9-logs
echo "== XD-all on unproved cones $(date +%T)"
./run_bench.py --foc-real-arith -c XD-all -p foc_04_filters,foc_10d_step_clarke,foc_12c_step_qloop,foc_11_step_invpark_clarke -t 300 -j 2 -m 2000 -o $R2/all.json --markdown $R2/all.md --logdir $R2/all-logs
echo "== done $(date +%T)"
