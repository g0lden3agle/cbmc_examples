#!/usr/bin/env bash
# E6 (overnight 2026-12-18): uav_13_step_ekf on the NaN-tolerant variant, D and D-cad, 3600 s.
# Question: does the variant property hold bit-precisely on EKF too (no config proved it in 900 s;
# results/nan-tolerant finding 5)? Gotos from results/nan-tolerant (gotos-nan-tolerant/).
R=$HOME/cbmc-dyadic-upstream/results/nan-tolerant-ekf
set -u
UP=$HOME/cbmc-dyadic-upstream
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"   # /tmp is a RAM tmpfs; SMT runs write big files
B=$HOME/cbmc_examples/test/cbmc/bench; cd "$B"
PROTO=$HOME/cbmc-bench/refine-congruence
echo "start $(date "+%F %H:%M") cbmc_examples $(git rev-parse --short HEAD), prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12)"
./run_bench.py --nan-tolerant -c D,D-cad -p uav_13_step_ekf -t 3600 -j 2 -m 2000 --no-goto \
  -o "$R/results.json" --markdown "$R/results.md" --logdir "$R/logs"
echo "end $(date '+%F %H:%M')"
