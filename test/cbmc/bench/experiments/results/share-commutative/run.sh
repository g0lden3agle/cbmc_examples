#!/usr/bin/env bash
# E4 (overnight 2026-12-18): commutative operand normalisation in the --share-float-ops cache (prototype patch v6).
# Usage: run.sh PHASE...   phases: unit | diff | foc | uav   (default: unit diff foc)
#   unit: unit tests in unit-tests/ (v6 binary, MiniSat, --no-standard-checks, 2 GB, at most 2 cbmc at a time)
#   diff: the 87-test regression differential of results/share-float-ops (same command), on v6
#   foc : Ax-cad (+ Ap-cad control) on foc_02l_mul_commutes; Ax-cad on the 3 hard FOC proofs with real * and /
#   uav : Ax-cad on the 10 UAV proofs (only if time is left)
R=$HOME/cbmc-dyadic-upstream/results/share-commutative
set -u
UP=$HOME/cbmc-dyadic-upstream
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"
B=$HOME/cbmc_examples/test/cbmc/bench
PROTO=$HOME/cbmc-bench/refine-congruence
CB=$PROTO/bench-cadical/build/bin/cbmc
echo "start $(date "+%F %H:%M") cbmc_examples $(git -C $B rev-parse --short HEAD), prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12), binary $(stat -c %y $CB | cut -c1-19)"

U=$R/unit-tests; L=$U/logs
one() {  # one NAME FILE TIMEOUT FLAGS...  -> one line: name verdict seconds shared-line
  local name=$1 file=$2 to=$3; shift 3
  local log=$L/$name.log t0 t1 rc v
  t0=$(date +%s.%N)
  ( ulimit -v 2000000; timeout "$to" "$CB" --no-standard-checks "$@" "$file" ) > "$log" 2>&1; rc=$?
  t1=$(date +%s.%N)
  case $rc in 0) v=SUCCESS;; 10) v=FAILED;; 124) v=TO;; *) v="ERROR($rc)";; esac
  printf '%-28s %-9s %6.1f s  %s\n' "$name" "$v" "$(echo "$t1 - $t0" | bc)" "$(grep -m1 -o 'operations shared:.*' "$log")"
}

phase_unit() {
  mkdir -p "$L"
  echo "unit start $(date '+%F %H:%M')"
  # the swapped operands must reach the formula (else the order/comm tests are vacuous)
  for f in comm order_fadd order_fmul16; do
    timeout 60 "$CB" --no-standard-checks --show-vcc "$U/$f.c" > "$L/$f.show-vcc.txt" 2>&1
  done
  # lane 1: order-independence of the upstream float circuits (no sharing), longer timeout
  ( one order_fadd.none   "$U/order_fadd.c"   300
    one order_fmul16.none "$U/order_fmul16.c" 300 ) > "$U/lane1.txt" &
  # lane 2: commuted tests without and with the flag; v5 unit tests with the flag
  ( for t in comm comm_plus comm_fmul comm_fadd comm_neg; do
      one "$t.none"  "$U/$t.c" 60
      one "$t.share" "$U/$t.c" 60 --share-float-ops
    done
    for t in int_ops div_var cast; do
      one "$t.share" "$UP/results/share-float-ops/unit-tests/$t.c" 60 --share-float-ops
    done ) > "$U/lane2.txt"
  wait
  cat "$U/lane2.txt" "$U/lane1.txt" | tee "$U/unit-results.txt"
  echo "unit end $(date '+%F %H:%M')"
}

phase_diff() {
  echo "diff start $(date '+%F %H:%M')"
  python3 "$UP/tools/diff_regression.py" --cbmc "$CB" --root "$PROTO/regression/cbmc" \
    --dirs-regex 'float|ieee|fma|round|nan|math|div|mult|mod|arith|fixedbv|sqrt|isinf|isnan|signbit|saturat|shift|shl|shr|overflow|cast|conversion|bitvector|^bv|unsigned|signed|integer|int[0-9_-]|_int|-int' \
    --variant default= --variant share=--share-float-ops --variant share-cad="--share-float-ops --sat-solver cadical" \
    -t 60 -j 2 -o "$R/regression-diff-v6.json" > "$R/regression-diff-v6.out" 2>&1
  python3 -c "import json,sys;d=json.load(open(sys.argv[1]))['summary'];print('tests',d['tests'],'disagreements',d['verdict_disagreements'],'unexpected',d['unexpected_vs_desc'],{k:(v['pass_as_expected'],v['timeouts'],v['errors']) for k,v in d['per_variant'].items()})" "$R/regression-diff-v6.json"
  echo "diff end $(date '+%F %H:%M')"
}

phase_foc() {
  cd "$B"
  echo "foc start $(date '+%F %H:%M')"
  # two lanes of one run each, i.e. at most 2 cbmc runs
  ./run_bench.py -c Ax-cad,Ap-cad -p foc_02l_mul_commutes -t 900 -j 1 -m 2000 \
    -o "$R/results-uf.json" --markdown "$R/results-uf.md" --logdir "$R/logs-uf" > "$R/foc-lane1.out" 2>&1 &
  ./run_bench.py --foc-real-arith -c Ax-cad -p 'foc_10_step_modes,foc_10b_step_idq,foc_11_step_invpark_clarke' \
    -t 900 -j 1 -m 2000 -o "$R/results-real.json" --markdown "$R/results-real.md" --logdir "$R/logs-real" > "$R/foc-lane2.out" 2>&1
  wait
  cat "$R/foc-lane1.out" "$R/foc-lane2.out"
  echo "foc end $(date '+%F %H:%M')"
}

phase_uav() {
  cd "$B"
  echo "uav start $(date '+%F %H:%M')"
  ./run_bench.py -c Ax-cad -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 --no-goto \
    -o "$R/results-uav.json" --markdown "$R/results-uav.md" --logdir "$R/logs-uav"
  echo "uav end $(date '+%F %H:%M')"
}

for p in ${@:-unit diff foc}; do "phase_$p"; done
echo "end $(date '+%F %H:%M')"
