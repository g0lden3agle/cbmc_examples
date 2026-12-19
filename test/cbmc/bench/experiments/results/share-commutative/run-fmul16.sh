#!/usr/bin/env bash
# E4 follow-up (overnight agent, 2026-12-19): the _Float16 multiplication order test timed out at 300 s with MiniSat.
# Again with CaDiCaL: lane 1 the original test (nondeterministic rounding mode) at 900 s; lane 2 one run per fixed
# rounding mode (order_fmul16_rm.c, -D RM=k) at 170 s each. Upstream circuits, no --share-float-ops. At most 2 cbmc.
R=$HOME/cbmc-dyadic-upstream/results/share-commutative
set -u
U=$R/unit-tests; L=$U/logs
PROTO=$HOME/cbmc-bench/refine-congruence
CB=$PROTO/bench-cadical/build/bin/cbmc
echo "start $(date "+%F %H:%M") prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12), binary $(stat -c %y $CB | cut -c1-19)"
one() {  # one NAME FILE TIMEOUT FLAGS...
  local name=$1 file=$2 to=$3; shift 3
  local log=$L/$name.log t0 t1 rc v
  t0=$(date +%s.%N)
  ( ulimit -v 2000000; timeout "$to" "$CB" --no-standard-checks --sat-solver cadical --verbosity 8 "$@" "$file" ) > "$log" 2>&1; rc=$?
  t1=$(date +%s.%N)
  case $rc in 0) v=SUCCESS;; 10) v=FAILED;; 124) v=TO;; *) v="ERROR($rc)";; esac
  printf '%-28s %-9s %6.1f s\n' "$name" "$v" "$(echo "$t1 - $t0" | bc)"
}
one order_fmul16.none.cad "$U/order_fmul16.c" 900 > "$U/fmul16-lane1.txt" &
( for k in 0 1 2 3 4; do one "order_fmul16_rm$k.none.cad" "$U/order_fmul16_rm.c" 170 -D RM=$k; done ) > "$U/fmul16-lane2.txt"
wait
cat "$U/fmul16-lane1.txt" "$U/fmul16-lane2.txt" | tee "$U/fmul16-results.txt"
echo "end $(date '+%F %H:%M')"
