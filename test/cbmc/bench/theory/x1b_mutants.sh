#!/bin/bash
# X1b soundness controls on the two newly proved FOC cones (orchestrator). Binary: x1b snapshot.
set -u
cd "$(dirname "$0")/.."
export TMPDIR=$HOME/cbmc-bench/tmp-exp FOC_MUL_UF=0 FOC_CBMC=$HOME/cbmc-bench/exp-bins/x1b/cbmc
R=$PWD/experiments/results/x1b-lazy-commutative/mutants; mkdir -p $R
run() { # name proof file old new flags
  local name=$1 proof=$2 file=$3 old=$4 new=$5 flags=$6
  echo "== $name ($proof, $flags) $(date +%T)"
  FOC_SOLVER_FLAGS="$flags" ./foc_mutant_proof.sh "$proof" "$file" "$old" "$new" 2>&1 | tail -3
  cp ../proofs/$proof/logs/foc_run.log "$R/$name.log" 2>/dev/null
  rm -rf ../proofs/$proof/gotos-real
}
C="--refine-dyadic --dyadic-lazy-commutative"
run invpark_beta_cos_to_sin foc_11a_step_invpark foc_transforms.c 'q31_mul(sc.cos, in.q)' 'q31_mul(sc.sin, in.q)' "$C"
run invpark_beta_d_to_q foc_11a_step_invpark foc_transforms.c 'q31_mul(sc.sin, in.d)' 'q31_mul(sc.sin, in.q)' "$C"
run invpark_commuted_ok foc_11a_step_invpark foc_transforms.c 'q31_mul(sc.sin, in.d)' 'q31_mul(in.d, sc.sin)' "$C"
run vlim_q_to_d foc_14_step_vlim foc_modulation.c 'q31_mul(factor, v.q)' 'q31_mul(factor, v.d)' "$C"
run vlim_hypot_dd foc_14_step_vlim foc_modulation.c 'q31_hypot(v.d, v.q)' 'q31_hypot(v.d, v.d)' "$C"
run vlim_commuted_ok foc_14_step_vlim foc_modulation.c 'q31_mul(factor, v.q)' 'q31_mul(v.q, factor)' "$C"
echo "== micro $(date +%T)"
export CBMC_EXP=$HOME/cbmc-bench/exp-bins/x1b/cbmc
theory/run_micro.py -d ~/cbmc-bench/exp-bins/x1b-tests/basis_experiments -k 'lazy_comm_int,lazy_comm_int_mutant,lazy_comm_float,lazy_comm_float_mutant,lazy_comm_q31' -c XD,XD-comm,Bzb -t 120 -j 2 -o experiments/results/x1b-lazy-commutative/micro
cd ~/cbmc_examples && git status --short hand-code | head
echo "== done $(date +%T)"
