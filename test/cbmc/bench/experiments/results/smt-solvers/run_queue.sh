#!/usr/bin/env bash
# Queued X2C bench for the SMT back ends. Waits for the given PID (the previous
# experiment's queue) and for the Bitwuzla build, runs the smoke tests, then
# runs each config that passed them: 10 proofs, 900 s, -j2, 2 GB per process.
set -u
D=$HOME/cbmc-dyadic-upstream/results/smt-solvers
ORDER=${ORDER:-"Bz Cv Ms Msa Bzb Z3"}
[ -n "${1:-}" ] && while kill -0 "$1" 2>/dev/null; do sleep 20; done
while pgrep -f build_bitwuzla.sh >/dev/null; do sleep 20; done
echo "start $(date '+%F %H:%M')"
export TMPDIR=$HOME/cbmc-bench/tmp-smt2   # CBMC's SMT2 files on disk; /tmp is tmpfs
mkdir -p "$TMPDIR"
cd "$HOME/cbmc_examples/test/cbmc/bench"
CONFIGS="$ORDER" "$D/smoke/smoke.sh" > "$D/smoke/smoke.out" 2>&1
cat "$D/smoke/smoke.out"
for c in $ORDER; do
  grep -qx "SMOKE OK $c" "$D/smoke/smoke.out" || { echo "skip $c (smoke test failed)"; continue; }
  ./run_bench.py -c "$c" -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 \
    -o "$D/results.json" --markdown "$D/results.md" --logdir "$D/logs" --no-goto
  rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null   # files left behind by killed runs
done
echo "end $(date '+%F %H:%M')"
