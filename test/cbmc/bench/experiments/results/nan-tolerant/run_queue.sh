#!/usr/bin/env bash
# NaN-tolerant harness variant (cbmc_examples: make UAV_NAN_TOLERANT=1,
# test/cbmc/include/uav_fp_compare.h). Waits for results/share-float-ops.
#  0. Non-vacuity: washout-regrouping mutant on uav_04 (variant build), FP-theory
#     Bitwuzla, assertion 1 only. Expect FAILED.
#  1. 10 UAV proofs: FP theory Bz, Ms, Z3, Cv (SMT2-fix build), then bit-precise
#     references Bzb, D, Ruc. 900 s, -j2, -m 2000.
set -u
UP=$HOME/cbmc-dyadic-upstream; R=$UP/results/nan-tolerant
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"
while pgrep -f "share-float-ops/run_queue.sh" >/dev/null; do sleep 30; done
cd "$HOME/cbmc_examples/test/cbmc/bench"
echo "0 start $(date '+%F %H:%M')"
( ulimit -v 2000000; UAV_NAN_TOLERANT=1 timeout 900 ./mutant_proof.sh uav_04_washout_block uav_autopilot.c \
  $'    y = y + (YAW_DAMPER_B1 * r);\n    y = y - (YAW_DAMPER_A0 * ap->yaw_out_old);' \
  $'    y = y + ((YAW_DAMPER_B1 * r) - (YAW_DAMPER_A0 * ap->yaw_out_old));' \
  "$HOME/cbmc-bench/smt2-fpa-struct/build/bin/cbmc" --bitwuzla --fpa \
  --external-smt2-solver "$HOME/cbmc-bench/bitwuzla/build/src/main/bitwuzla" \
  --property harness.assertion.1 ) > "$R/mutant-washout-Bz.log" 2>&1
grep -E "^VERIFICATION|^\[harness" "$R/mutant-washout-Bz.log"
rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
for c in Bz Ms Z3 Cv Bzb D Ruc; do
  echo "$c start $(date '+%F %H:%M')"
  ./run_bench.py --nan-tolerant -c "$c" -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 \
    -o "$R/results.json" --markdown "$R/results.md" --logdir "$R/logs" --no-goto
  rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
done
echo "end $(date '+%F %H:%M')"
