#!/bin/bash
# Loose ends L2 (crosswise congruence + integer point lemmas on the --refine-congruence prototype) and
# L3 (the three D-vs-Ruc gap mechanisms), doc/handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md Tasks 2-3.
# Binary: snapshot of paper/refine-congruence f34cf82a77 (~/cbmc-bench/exp-bins/refcong-v7/cbmc).
# At most 2 cbmc at a time, 2000 MB each.
set -u
cd "$(dirname "$0")/.."
export TMPDIR=$HOME/cbmc-bench/tmp-exp
V7=$HOME/cbmc-bench/exp-bins/refcong-v7/cbmc
REF=$HOME/cbmc-bench/exp-bins/refcong-v5-ref/cbmc   # 231236a902-dirty build (v6 code; same --refine-* path as v5)
export CBMC_REFCONG=$V7
C=experiments/results/refine-congruence-comm; G=experiments/results/refine-gap-ablation
mkdir -p $C $G
RB() { ./run_bench.py -m 2000 "$@"; }
CONES=foc_04_filters,foc_10d_step_clarke,foc_10f_step_park,foc_11a_step_invpark,foc_12c_step_qloop,foc_14_step_vlim
GAP=uav_13_step_ekf,uav_14_step_gps,uav_16_step_longitudinal

echo "== L2 invariance: Ruc on v7 and on the reference build $(date +%T)"
RB -c Ruc,Ruc-cad -p uav_04_washout_block,uav_10_step_modes -t 300 -j 2 -o $C/invariance-v7.json --markdown $C/invariance-v7.md --logdir $C/invariance-v7-logs
CBMC_REFCONG=$REF RB -c Ruc,Ruc-cad -p uav_04_washout_block,uav_10_step_modes -t 300 -j 2 -o $C/invariance-ref.json --markdown $C/invariance-ref.md --logdir $C/invariance-ref-logs

echo "== L2 micro $(date +%T)"
theory/run_micro.py -d ~/cbmc-bench/exp-bins/x1b-tests/basis_experiments -k 'lazy_comm_int,lazy_comm_int_mutant,lazy_comm_float,lazy_comm_float_mutant,lazy_comm_q31' -c Ruc,Rucc,Rucci -t 120 -j 2 -o $C/micro

echo "== L2 FOC cones (real arithmetic) $(date +%T)"
RB --foc-real-arith -c Rucc-cad,Rucci-cad -p $CONES -t 300 -j 2 -o $C/foc6-real.json --markdown $C/foc6-real.md --logdir $C/foc6-logs
RB --foc-real-arith -c Rucci -p foc_10f_step_park,foc_11a_step_invpark,foc_14_step_vlim -t 300 -j 2 -o $C/foc6-real.json --markdown $C/foc6-real.md --logdir $C/foc6-logs

echo "== L2 UAV smoke $(date +%T)"
RB -c Rucc-cad,Rucci-cad -p uav_04_washout_block,uav_10_step_modes -t 300 -j 2 -o $C/smoke.json --markdown $C/smoke.md --logdir $C/smoke-logs

echo "== L2 FOC mutants (Rucci-cad) $(date +%T)"
M=$PWD/$C/mutants; mkdir -p $M
fm() { # name proof file old new
  echo "-- $1 $(date +%T)"
  FOC_MUL_UF=0 FOC_CBMC=$V7 FOC_SOLVER_FLAGS="--refine-arithmetic --refine-congruence --refine-congruence-comm --refine-int-point --sat-solver cadical" \
    timeout -k 10 600 ./foc_mutant_proof.sh "$2" "$3" "$4" "$5" 2>&1 | tail -3
  cp ../proofs/$2/logs/foc_run.log "$M/$1.log" 2>/dev/null
  rm -rf ../proofs/$2/gotos-real
}
fm invpark_beta_cos_to_sin foc_11a_step_invpark foc_transforms.c 'q31_mul(sc.cos, in.q)' 'q31_mul(sc.sin, in.q)'
fm invpark_beta_d_to_q foc_11a_step_invpark foc_transforms.c 'q31_mul(sc.sin, in.d)' 'q31_mul(sc.sin, in.q)'
fm invpark_commuted_ok foc_11a_step_invpark foc_transforms.c 'q31_mul(sc.sin, in.d)' 'q31_mul(in.d, sc.sin)'
fm vlim_q_to_d foc_14_step_vlim foc_modulation.c 'q31_mul(factor, v.q)' 'q31_mul(factor, v.d)'
fm vlim_hypot_dd foc_14_step_vlim foc_modulation.c 'q31_hypot(v.d, v.q)' 'q31_hypot(v.d, v.d)'
fm vlim_commuted_ok foc_14_step_vlim foc_modulation.c 'q31_mul(factor, v.q)' 'q31_mul(v.q, factor)'

echo "== L3 soundness: washout mutant under Ruc-gap-cad $(date +%T)"
( ulimit -v 2000000; timeout -k 10 900 ./mutant_proof.sh uav_04_washout_block uav_autopilot.c \
  $'    y = y + (YAW_DAMPER_B1 * r);\n    y = y - (YAW_DAMPER_A0 * ap->yaw_out_old);' \
  $'    y = y + ((YAW_DAMPER_B1 * r) - (YAW_DAMPER_A0 * ap->yaw_out_old));' \
  "$V7" --refine-arithmetic --refine-congruence --max-node-refinement 24 --refine-trivial-bypass --refine-topo-taint --sat-solver cadical ) \
  > $G/washout_mutant.out 2>&1; echo "rc=$?" >> $G/washout_mutant.out; tail -4 $G/washout_mutant.out
RB -c Ruc-gap,Ruc-gap-cad -p uav_04_washout_block,uav_10_step_modes -t 300 -j 2 -o $G/smoke.json --markdown $G/smoke.md --logdir $G/smoke-logs

echo "== L3 gap proofs, 900 s $(date +%T)"
RB -c Ruc-gap-cad,Ruc-m24-cad,Ruc-tb-cad,Ruc-tt-cad,Ruc-gap -p $GAP -t 900 -j 2 -o $G/results.json --markdown $G/results.md --logdir $G/logs
echo "== done $(date +%T)"
