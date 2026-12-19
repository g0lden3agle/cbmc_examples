#!/usr/bin/env bash
# E5 (overnight 2026-12-18): screening sweep (300 s) of the FOC proofs that pass quickly with the UF abstraction,
# now with real * and / (make FOC_MUL_UF=0). Question: for which proofs is the hand abstraction unnecessary, and
# which method gets furthest without it? Baseline: Ap-cad with the abstraction (same timeout).
# Ax-cad is whatever --share-float-ops patch the prototype has at start (v5, or v6 after E4): see the sha1 line.
R=$HOME/cbmc-dyadic-upstream/results/foc-real-sweep
set -u
UP=$HOME/cbmc-dyadic-upstream
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"   # /tmp is a RAM tmpfs; SMT runs write big files
B=$HOME/cbmc_examples/test/cbmc/bench; cd "$B"
PROTO=$HOME/cbmc-bench/refine-congruence
echo "start $(date "+%F %H:%M") cbmc_examples $(git rev-parse --short HEAD), prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12)"
P='foc_02g_q31_mul,foc_02h_q31_gain,foc_03_pi_block,foc_04_filters,foc_10a_step_startup,foc_10c_step_fault,foc_10d_step_clarke,foc_10e_step_trig,foc_10f_step_park,foc_10g_step_speed,foc_11a_step_invpark,foc_11b_step_invclarke,foc_12a_step_radius,foc_12b_step_dloop,foc_12c_step_qloop,foc_13_step_speedpi,foc_14_step_vlim,foc_15a_step_buscomp,foc_15b_step_minmax,foc_15c_step_duty'
echo "uf start $(date '+%F %H:%M')"
./run_bench.py -c Ap-cad -p "$P" -t 300 -j 2 -m 2000 \
  -o "$R/results-uf.json" --markdown "$R/results-uf.md" --logdir "$R/logs-uf"
echo "real start $(date '+%F %H:%M')"
./run_bench.py --foc-real-arith -c Ap-cad,Ax-cad,Ruc-cad,Bzb -p "$P" -t 300 -j 2 -m 2000 \
  -o "$R/results-real.json" --markdown "$R/results-real.md" --logdir "$R/logs-real"
rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
echo "end $(date '+%F %H:%M')"
