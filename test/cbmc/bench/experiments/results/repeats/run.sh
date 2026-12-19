#!/usr/bin/env bash
# E7 (overnight 2026-12-18): timing variance. Repeats (rep 2 and 3) of every UAV proof (default harness) that
# D, D-cad, Ruc, Ruc-cad and Bzb each PROVED in its reference run; TO cells are not repeated (too expensive).
# Reference runs: D, D-cad: cbmc_examples bench/results.json; Ruc: results/refine-congruence; Ruc-cad:
# results/ruc-cadical (E1); Bzb: results/smt-solvers. Usage: run.sh [reps...]  (default: 2 3)
R=$HOME/cbmc-dyadic-upstream/results/repeats
set -u
UP=$HOME/cbmc-dyadic-upstream
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"   # /tmp is a RAM tmpfs; SMT runs write big files
B=$HOME/cbmc_examples/test/cbmc/bench; cd "$B"
PROTO=$HOME/cbmc-bench/refine-congruence
echo "start $(date "+%F %H:%M") cbmc_examples $(git rev-parse --short HEAD), prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12)"
declare -A SRC=([D]=$B/results.json [D-cad]=$B/results.json [Ruc]=$UP/results/refine-congruence/results.json \
  [Ruc-cad]=$UP/results/ruc-cadical/results.json [Bzb]=$UP/results/smt-solvers/results.json)
for rep in ${@:-2 3}; do
  for c in D D-cad Ruc Ruc-cad Bzb; do
    [ -f "${SRC[$c]}" ] || { echo "skip $c: no reference ${SRC[$c]}"; continue; }
    P=$(python3 -c "import json,sys;U={'uav_02_math_blocks','uav_03_pi_block','uav_04_washout_block'};d=json.load(open(sys.argv[1]));print(','.join(sorted(k.split('|')[0] for k,v in d.items() if k.split('|')[1]==sys.argv[2] and (k.split('|')[0] in U or k.split('|')[0][:5]=='uav_1') and v.get('verdict')=='SUCCESS')))" "${SRC[$c]}" "$c")
    [ -n "$P" ] || { echo "skip $c: nothing proved"; continue; }
    echo "rep $rep $c start $(date '+%F %H:%M'): $P"
    ./run_bench.py -c "$c" -p "$P" -t 900 -j 2 -m 2000 --no-goto \
      -o "$R/results-rep$rep.json" --markdown "$R/results-rep$rep.md" --logdir "$R/logs-rep$rep"
    rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
  done
done
echo "end $(date '+%F %H:%M')"
