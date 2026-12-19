#!/usr/bin/env bash
# E5 second follow-up (overnight agent, 2026-12-19, not in the plan; slots free, worst case ~1.5 h, ends before 07:30):
# Ax-cad and Bzb at 900 s on the 6 FOC proofs that Ruc-cad could not prove in 900 s (ruc-cad-900). Question: does any
# other method prove them with a longer budget, i.e. do they really need the hand abstraction? Ap-cad is left out:
# Ax-cad (Ap-cad + sharing) proved a superset of Ap-cad's real-arithmetic proofs in E5. Real arithmetic only, so the
# FOC uf_gen make race (UF mode) cannot occur. Deletes only the smt2_dec_* temp files created during this run.
R=$HOME/cbmc-dyadic-upstream/results/foc-real-sweep/others-900
set -u
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"
MARK=$R/.start-marker; touch "$MARK"
B=$HOME/cbmc_examples/test/cbmc/bench; cd "$B"
PROTO=$HOME/cbmc-bench/refine-congruence
echo "start $(date "+%F %H:%M") cbmc_examples $(git rev-parse --short HEAD), prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12)"
P='foc_04_filters,foc_10d_step_clarke,foc_10f_step_park,foc_11a_step_invpark,foc_12c_step_qloop,foc_14_step_vlim'
./run_bench.py --foc-real-arith -c Ax-cad,Bzb -p "$P" -t 900 -j 2 -m 2000 \
  -o "$R/results.json" --markdown "$R/results.md" --logdir "$R/logs"
find "$TMPDIR" -maxdepth 1 -name 'smt2_dec_*' -newer "$MARK" -print -delete
rm -f "$MARK"
echo "end $(date '+%F %H:%M')"
