#!/usr/bin/env bash
# E5 follow-up (overnight agent, 2026-12-19, not in the plan; uses the slots left before the 06:30 cutoff):
# Ruc-cad, the best real-arithmetic config of the 300 s screening, at 900 s on the 8 FOC proofs that no config proved
# in 300 s. Question: which of them need the hand abstraction, and which are only slower without it?
R=$HOME/cbmc-dyadic-upstream/results/foc-real-sweep/ruc-cad-900
set -u
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"
B=$HOME/cbmc_examples/test/cbmc/bench; cd "$B"
PROTO=$HOME/cbmc-bench/refine-congruence
echo "start $(date "+%F %H:%M") cbmc_examples $(git rev-parse --short HEAD), prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12)"
P='foc_04_filters,foc_10a_step_startup,foc_10d_step_clarke,foc_10f_step_park,foc_11a_step_invpark,foc_12a_step_radius,foc_12c_step_qloop,foc_14_step_vlim'
./run_bench.py --foc-real-arith -c Ruc-cad -p "$P" -t 900 -j 2 -m 2000 \
  -o "$R/results.json" --markdown "$R/results.md" --logdir "$R/logs"
echo "end $(date '+%F %H:%M')"
