#!/usr/bin/env bash
# Queue v3 (2026-12-18 ~03:00), after queue v2 (run2.out).
#  0. One counterexample trace (Bitwuzla, FP theory, uav_11 filters) to check
#     that the step-proof FAILEDs are NaN-payload ones like washout's.
#  1. Bzb: Bitwuzla bit-precise (CBMC bit-blasts floats; Boolector mode).
#     Valid for UNSAT answers only (CBMC can't read Bitwuzla's model), which
#     is every X2C proof; an ERROR here means "sat" and must be investigated.
#  2. Bzbn: the same with Bitwuzla's abstraction module off (NPZ24 ablation).
#  3. Msa: MathSAT FP theory with ACDCL (-theory.fp.mode=2), SMT2-fix build.
#     Smoke: correct, but x*y==y*x took >120 s.
#  4. Cvb: cvc5 bit-precise (smoke: x*y==y*x >120 s; likely all TO).
# 900 s, -j2, -m 2000, TMPDIR on disk.
set -u
UP=$HOME/cbmc-dyadic-upstream; D=$UP/results/smt-solvers
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"
P=$HOME/cbmc_examples/test/cbmc/proofs
echo "0 start $(date '+%F %H:%M')"
( ulimit -v 2000000; timeout 900 "$HOME/cbmc-bench/smt2-fpa-struct/build/bin/cbmc" \
  --slice-formula --no-standard-checks --flush --object-bits 8 \
  --unwindset initRamTables.0:44,initTableStruct.0:3,mbd_uav_set_switch_group.0:12,mbd_uav_switch_group_consistent.0:12 \
  --unwind 1 --unwinding-assertions --bitwuzla --fpa \
  --external-smt2-solver "$HOME/cbmc-bench/bitwuzla/build/src/main/bitwuzla" --trace \
  "$P/uav_11_step_filters/gotos/uav_11_step_filters_harness.goto" > "$D/trace-uav_11-Bz.txt" 2>&1 )
rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
cd "$HOME/cbmc_examples/test/cbmc/bench"
for c in Bzb Bzbn Msa Cvb; do
  echo "$c start $(date '+%F %H:%M')"
  ./run_bench.py -c "$c" -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 \
    -o "$D/results.json" --markdown "$D/results.md" --logdir "$D/logs" --no-goto
  rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
done
echo "end $(date '+%F %H:%M')"
