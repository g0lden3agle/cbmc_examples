#!/usr/bin/env bash
# Q5 follow-up (2026-12-19, Scott: "go with your recommendations"): the two default-harness UAV cells that D / D-cad did
# NOT prove in the committed benchmark (bench/results.json, run 3 at a time with -m 2200), rerun under the setting of
# every other result (two runs at a time, -m 2000, 900 s): D on uav_02_math_blocks, D-cad on uav_13_step_ekf.
# E7 (../README.md) already repeated every cell they did prove. One run_bench per cell, both at once: 2 cbmc runs.
R=$HOME/cbmc-dyadic-upstream/results/repeats/j2-missing
set -u
B=$HOME/cbmc_examples/test/cbmc/bench; cd "$B"
echo "start $(date "+%F %H:%M:%S") cbmc_examples $(git rev-parse --short HEAD)"
./run_bench.py -c D -p uav_02_math_blocks -t 900 -j 1 -m 2000 --no-goto \
  -o "$R/results-D.json" --markdown "$R/results-D.md" --logdir "$R/logs" > "$R/D.out" 2>&1 &
./run_bench.py -c D-cad -p uav_13_step_ekf -t 900 -j 1 -m 2000 --no-goto \
  -o "$R/results-D-cad.json" --markdown "$R/results-D-cad.md" --logdir "$R/logs" > "$R/D-cad.out" 2>&1 &
wait
cat "$R/D.out" "$R/D-cad.out"
echo "end $(date '+%F %H:%M:%S')"
