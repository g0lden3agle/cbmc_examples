#!/bin/bash
# Task 4.2 item 3: non-vacuity mutants and smoke benchmarks for the cand/upstream-superset build
# (~/cbmc-bench/superset/{build,bench-cadical/build}/bin/cbmc). At most 2 cbmc at a time, 2000 MB each.
set -u
cd "$(dirname "$0")/.."
export TMPDIR=$HOME/cbmc-bench/tmp-exp
S=$HOME/cbmc-bench/superset/build/bin/cbmc
SC=$HOME/cbmc-bench/superset/bench-cadical/build/bin/cbmc
R=experiments/results/upstream-superset; mkdir -p $R/mutants
DY="--refine-dyadic --share-float-ops --share-commutative"
RF="--refine-arithmetic --refine-congruence --refine-int-point --max-node-refinement 24 --refine-trivial-bypass --refine-topo-taint --sat-solver cadical"

um() { # name proof file old new cbmc flags...
  local name=$1 proof=$2 file=$3 old=$4 new=$5; shift 5
  ( ulimit -v 2048000; timeout -k 10 900 ./mutant_proof.sh "$proof" "$file" "$old" "$new" "$@" ) > $R/mutants/$name.out 2>&1
  echo "$name rc=$? $(grep -m1 -E '^VERIFICATION' $R/mutants/$name.out) $(grep -m1 -E '^time ' $R/mutants/$name.out)"
}
echo "== UAV mutants (S-dyadic, S-refine-cad), 2 at a time $(date +%T)"
LATCH=('*latched = (command >= threshold);' '*latched = (command > threshold);')
WASH=($'    y = y + (YAW_DAMPER_B1 * r);\n    y = y - (YAW_DAMPER_A0 * ap->yaw_out_old);' $'    y = y + ((YAW_DAMPER_B1 * r) - (YAW_DAMPER_A0 * ap->yaw_out_old));')
GPS=('uav_safe_div(tan_phi, vg_floor) * UAV_GRAVITY' 'uav_safe_div(tan_phi * UAV_GRAVITY, vg_floor)')
um uav10_latch_S-dyadic uav_10_step_modes uav_math.c "${LATCH[@]}" $S $DY &
um uav10_latch_S-refine-cad uav_10_step_modes uav_math.c "${LATCH[@]}" $SC $RF &
wait
um uav12_washout_S-dyadic uav_12_step_rudder uav_autopilot.c "${WASH[@]}" $S $DY &
um uav12_washout_S-refine-cad uav_12_step_rudder uav_autopilot.c "${WASH[@]}" $SC $RF &
wait
um uav14_gps_S-dyadic uav_14_step_gps uav_gps_smoother.c "${GPS[@]}" $S $DY &
um uav14_gps_S-refine-cad uav_14_step_gps uav_gps_smoother.c "${GPS[@]}" $SC $RF &
wait

echo "== FOC mutants (real arithmetic), serial $(date +%T)"
fm() { # name cbmc flags proof file old new
  local name=$1 cbmc=$2 flags=$3; shift 3
  FOC_MUL_UF=0 FOC_CBMC=$cbmc FOC_SOLVER_FLAGS="$flags" timeout -k 10 600 ./foc_mutant_proof.sh "$@" > $R/mutants/$name.out 2>&1
  echo "$name rc=$? $(grep -E '\| (PASS|FAIL|TIMEOUT|ERROR) \|' $R/mutants/$name.out | tail -1)"
  rm -rf ../proofs/$2/gotos-real 2>/dev/null; rm -rf ../proofs/$1/gotos-real 2>/dev/null
}
for cfg in S-dyadic S-refine-cad; do
  if [ $cfg = S-dyadic ]; then B=$S; F=$DY; else B=$SC; F=$RF; fi
  fm park_alpha_cos_to_sin_$cfg $B "$F" foc_10f_step_park foc_transforms.c 'q31_mul(in.alpha, sc.cos)' 'q31_mul(in.alpha, sc.sin)'
  fm invpark_beta_cos_to_sin_$cfg $B "$F" foc_11a_step_invpark foc_transforms.c 'q31_mul(sc.cos, in.q)' 'q31_mul(sc.sin, in.q)'
  fm invpark_beta_d_to_q_$cfg $B "$F" foc_11a_step_invpark foc_transforms.c 'q31_mul(sc.sin, in.d)' 'q31_mul(sc.sin, in.q)'
  fm invpark_commuted_ok_$cfg $B "$F" foc_11a_step_invpark foc_transforms.c 'q31_mul(sc.sin, in.d)' 'q31_mul(in.d, sc.sin)'
  fm vlim_q_to_d_$cfg $B "$F" foc_14_step_vlim foc_modulation.c 'q31_mul(factor, v.q)' 'q31_mul(factor, v.d)'
  fm vlim_hypot_dd_$cfg $B "$F" foc_14_step_vlim foc_modulation.c 'q31_hypot(v.d, v.q)' 'q31_hypot(v.d, v.d)'
  fm vlim_commuted_ok_$cfg $B "$F" foc_14_step_vlim foc_modulation.c 'q31_mul(factor, v.q)' 'q31_mul(v.q, factor)'
done
rm -rf ../proofs/foc_*/gotos-real
git -C ~/cbmc_examples status --short hand-code

echo "== smoke (300 s, -j2) $(date +%T)"
RB() { ./run_bench.py -m 2000 -t 300 -j 2 "$@"; }
RB -c S-default,S-eager-cad,S-refine-cad,S-dyadic,S-dyadic-cad -p uav_02_math_blocks,uav_04_washout_block,uav_10_step_modes,blinky_04_led_inductive,blinky_05_master_inductive \
  -o $R/smoke.json --markdown $R/smoke.md --logdir $R/smoke-logs
RB --foc-real-arith -c S-eager-cad,S-refine-cad,S-dyadic,S-dyadic-cad -p foc_10f_step_park,foc_11a_step_invpark,foc_14_step_vlim \
  -o $R/smoke-foc-real.json --markdown $R/smoke-foc-real.md --logdir $R/smoke-foc-real-logs
echo "== done $(date +%T)"
