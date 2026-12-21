#!/bin/bash
# L3 follow-up: which pair of gap mechanisms carries Ruc-gap-cad, and is its EKF proof non-vacuous?
# Binary: ~/cbmc-bench/exp-bins/refcong-v7/cbmc (paper/refine-congruence f34cf82a77). 2 cbmc at a time, 2000 MB.
set -u
cd "$(dirname "$0")/.."
export TMPDIR=$HOME/cbmc-bench/tmp-exp
V7=$HOME/cbmc-bench/exp-bins/refcong-v7/cbmc
export CBMC_REFCONG=$V7
G=experiments/results/refine-gap-ablation
GAP=uav_13_step_ekf,uav_14_step_gps,uav_16_step_longitudinal
GAPFLAGS="--refine-arithmetic --refine-congruence --max-node-refinement 24 --refine-trivial-bypass --refine-topo-taint --sat-solver cadical"

echo "== EKF mutant under Ruc-gap-cad (900 s) $(date +%T)"
( ulimit -v 2048000; timeout -k 10 900 ./mutant_proof.sh uav_13_step_ekf uav_attitude_ekf.c \
  'const float pred = m->h + (m->c_theta * (b->theta - lin->theta));' 'const float pred = m->h;' \
  "$V7" $GAPFLAGS ) > $G/ekf_mutant.out 2>&1; echo "rc=$?" >> $G/ekf_mutant.out; tail -5 $G/ekf_mutant.out

echo "== pairs + repeat of Ruc-gap-cad (900 s) $(date +%T)"
./run_bench.py -m 2000 -c Ruc-m24tb-cad,Ruc-m24tt-cad,Ruc-tbtt-cad,Ruc-gap-cad -p $GAP -t 900 -j 2 \
  -o $G/pairs.json --markdown $G/pairs.md --logdir $G/pairs-logs
echo "== done $(date +%T)"
