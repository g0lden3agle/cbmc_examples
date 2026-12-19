#!/usr/bin/env bash
# Eager CBMC with and without --share-float-ops on the 10 UAV proofs.
# Same binary for both (prototype build of develop 231236a902, MiniSat);
# 900 s, -j2, -m 2000.
set -u
R=$HOME/cbmc-dyadic-upstream/results/share-float-ops
cd "$HOME/cbmc_examples/test/cbmc/bench"
for c in As Ap; do
  echo "$c start $(date '+%F %H:%M')"
  ./run_bench.py -c "$c" -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 \
    -o "$R/results.json" --markdown "$R/results.md" --logdir "$R/logs" --no-goto
done
echo "end $(date '+%F %H:%M')"
