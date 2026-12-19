#!/usr/bin/env bash
# Extended sharing (patch v5: float arithmetic + typecasts + integer ops).
# Waits for results/nan-tolerant. Then: regression differential, Ax-cad,
# Ap-cad (same-binary control), Ax (MiniSat, compare with As = patch v4).
set -u
UP=$HOME/cbmc-dyadic-upstream; R=$UP/results/share-float-ops
CB=$HOME/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc
while pgrep -f "nan-tolerant/run_queue.sh" >/dev/null; do sleep 60; done
echo "regression start $(date '+%F %H:%M')"
python3 "$UP/tools/diff_regression.py" --cbmc "$CB" --root "$HOME/cbmc-bench/refine-congruence/regression/cbmc" \
  --dirs-regex 'float|ieee|fma|round|nan|math|div|mult|mod|arith|fixedbv|sqrt|isinf|isnan|signbit|saturat|shift|shl|shr|overflow|cast|conversion|bitvector|^bv|unsigned|signed|integer|int[0-9_-]|_int|-int' \
  --variant default= --variant share=--share-float-ops --variant share-cad="--share-float-ops --sat-solver cadical" \
  -t 60 -j 2 -o "$R/regression-diff.json" > "$R/regression-diff.out" 2>&1
tail -5 "$R/regression-diff.out"
cd "$HOME/cbmc_examples/test/cbmc/bench"
for c in Ax-cad Ap-cad Ax; do
  echo "$c start $(date '+%F %H:%M')"
  ./run_bench.py -c "$c" -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 \
    -o "$R/results.json" --markdown "$R/results.md" --logdir "$R/logs" --no-goto
done
echo "end $(date '+%F %H:%M')"
