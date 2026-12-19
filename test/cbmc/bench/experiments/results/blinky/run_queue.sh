#!/usr/bin/env bash
# Blinky family (X2C FiP16 / Q15 fixed-point, ~10 blocks) under the main
# configs. Queued after results/smt-solvers. Gotos are built by run_bench.
set -u
D=$HOME/cbmc-dyadic-upstream/results/blinky
CONFIGS=${CONFIGS:-"A Ru Ruc D P Bz Cv Ms Msa Z3"}
[ -n "${1:-}" ] && while kill -0 "$1" 2>/dev/null; do sleep 20; done
echo "start $(date '+%F %H:%M')"
export TMPDIR=$HOME/cbmc-bench/tmp-smt2
SMOKE=$HOME/cbmc-dyadic-upstream/results/smt-solvers/smoke/smoke.out
cd "$HOME/cbmc_examples/test/cbmc/bench"
for c in $CONFIGS; do
  case $c in Bz|Cv|Ms|Msa|Z3)
    grep -qx "SMOKE OK $c" "$SMOKE" 2>/dev/null || { echo "skip $c (no passing smoke test)"; continue; } ;;
  esac
  ./run_bench.py -c "$c" -p 'blinky_*' -t 900 -j 2 -m 2000 \
    -o "$D/results.json" --markdown "$D/results.md" --logdir "$D/logs"
  rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
done
echo "end $(date '+%F %H:%M')"
