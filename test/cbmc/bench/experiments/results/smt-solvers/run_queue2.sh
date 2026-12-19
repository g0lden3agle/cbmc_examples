#!/usr/bin/env bash
# Overnight queue, v2 (replaces run_queue.sh, stopped 23:28 after the SMT2
# interoperability problems in README "Status"). Only configs that pass their
# smoke tests run. 900 s, -j2, -m 2000 per process, TMPDIR on disk.
#  A. Z3b (bit-precise z3) on the 10 UAV proofs.
#  B. Blinky family: A, Ru, Ruc, D, P, Z3b.
#  C. After the SMT2-fix build: FP-theory configs (Bz Cv Ms Msa Z3) smoke,
#     then UAV and blinky for those that pass.
set -u
UP=$HOME/cbmc-dyadic-upstream
D=$UP/results/smt-solvers
B=$UP/results/blinky
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"
cd "$HOME/cbmc_examples/test/cbmc/bench"
bench() {  # config, proofs, outdir, [--no-goto]
  ./run_bench.py -c "$1" -p "$2" -t 900 -j 2 -m 2000 -o "$3/results.json" \
    --markdown "$3/results.md" --logdir "$3/logs" ${4:-}
  rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
}
echo "A start $(date '+%F %H:%M')"
grep -qx "SMOKE OK Z3b" "$D/smoke/smoke-bitprecise.out" && bench Z3b 'uav_1[0-6]_*,uav_0[2-4]_*' "$D" --no-goto
echo "B start $(date '+%F %H:%M')"
for c in A Ru Ruc D P Z3b; do bench "$c" 'blinky_*' "$B"; done
echo "C wait for build $(date '+%F %H:%M')"
while pgrep -f "ninja -j1 cbmc" >/dev/null; do sleep 30; done
if [ -x "$HOME/cbmc-bench/smt2-fpa-struct/build/bin/cbmc" ]; then
  CONFIGS="Bz Cv Ms Msa Z3" "$D/smoke/smoke.sh" > "$D/smoke/smoke-fp.out" 2>&1
  cat "$D/smoke/smoke-fp.out"
  for c in Bz Cv Ms Msa Z3; do
    grep -qx "SMOKE OK $c" "$D/smoke/smoke-fp.out" || { echo "skip $c"; continue; }
    bench "$c" 'uav_1[0-6]_*,uav_0[2-4]_*' "$D" --no-goto
  done
  for c in Bz Cv Ms Msa Z3; do
    grep -qx "SMOKE OK $c" "$D/smoke/smoke-fp.out" && bench "$c" 'blinky_*' "$B" --no-goto
  done
else
  echo "SMT2-fix build missing; phase C skipped"
fi
echo "end $(date '+%F %H:%M')"
