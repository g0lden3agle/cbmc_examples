#!/usr/bin/env bash
# Q1 (2026-12-19): concurrency test of test/cbmc/bench/foc_uf_gen.sh. The committed version (f0b557d, copied
# here) against the changed one in the working tree. No cbmc runs: cp/sed only, and `make print-cbmc-args`, which
# only parses the proof Makefile (it runs the generator) and echoes the flags.
#  1. Script level: per version, ROUNDS rounds of N concurrent runs into one existing output directory, while a
#     reader compares q31.c with a reference copy in a loop. Counts failed runs, partial files seen by the reader,
#     and differences from the reference after each round.
#  2. End to end, changed version only: ROUNDS rounds of N concurrent `make -s -C foc_10b_step_idq print-cbmc-args`
#     (the call that crashed run_bench.py in E2), then uf_gen/ compared with a fresh generation.
set -u
R=$HOME/cbmc-dyadic-upstream/results/foc-uf-gen-race; W=$R/work; rm -rf "$W"; mkdir -p "$W"
X=$HOME/Documents/X2C; H=$HOME/cbmc_examples/hand-code/foc
NEW=$HOME/cbmc_examples/test/cbmc/bench/foc_uf_gen.sh; OLD=$R/foc_uf_gen.f0b557d.sh
N=${N:-16}; ROUNDS=${ROUNDS:-10}
echo "start $(date '+%F %H:%M:%S'); N=$N concurrent runs x $ROUNDS rounds; changed script sha1 $(sha1sum < "$NEW" | cut -c1-12)"
"$OLD" "$W/ref" "$X" "$H" 0
for v in old new; do
  S=$OLD; [ $v = new ] && S=$NEW
  D=$W/$v; "$S" "$D" "$X" "$H" 0
  fail=0; partial=0; diffs=0
  for r in $(seq "$ROUNDS"); do
    ( n=0; while [ ! -e "$W/stop" ]; do cmp -s "$W/ref/q31.c" "$D/q31.c" || n=$((n+1)); done; echo $n > "$W/reader" ) &
    rd=$!
    pids=(); for i in $(seq "$N"); do "$S" "$D" "$X" "$H" 0 2>>"$W/$v.stderr" & pids+=($!); done
    for p in "${pids[@]}"; do wait "$p" || fail=$((fail+1)); done
    touch "$W/stop"; wait "$rd"; rm -f "$W/stop"; partial=$((partial + $(cat "$W/reader")))
    diff -r -x '.foc_uf_gen.*' "$W/ref" "$D" >/dev/null || diffs=$((diffs+1))
  done
  left=$(find "$D" -name '.foc_uf_gen.*' | wc -l)
  echo "$v: $((N*ROUNDS)) runs, $fail failed; reader saw a q31.c different from the reference $partial times; rounds ending with output != reference: $diffs of $ROUNDS; staging dirs left: $left"
  [ -s "$W/$v.stderr" ] && { echo "  $v stderr (first 3 distinct lines):"; sort "$W/$v.stderr" | uniq -c | sort -rn | head -3 | cut -c1-160; }
done
P=$HOME/cbmc_examples/test/cbmc/proofs/foc_10b_step_idq; fail=0
for r in $(seq "$ROUNDS"); do
  pids=(); for i in $(seq "$N"); do make -s -C "$P" print-cbmc-args >/dev/null 2>>"$W/make.stderr" & pids+=($!); done
  for p in "${pids[@]}"; do wait "$p" || fail=$((fail+1)); done
done
FF=$(make -s -C "$P" -p print-cbmc-args 2>/dev/null | sed -n 's/^FOC_FLOAT_UF[ :?]*= *//p' | head -1)
"$NEW" "$W/ref-10b" "$X" "$H" "${FF:-0}"
if diff -r -x '.foc_uf_gen.*' "$W/ref-10b" "$P/uf_gen" >/dev/null; then same=yes; else same=NO; fi
echo "make print-cbmc-args on foc_10b_step_idq (FOC_FLOAT_UF=${FF:-0}): $((N*ROUNDS)) runs, $fail failed; uf_gen identical to a fresh generation: $same; staging dirs left: $(find "$P/uf_gen" -name '.foc_uf_gen.*' | wc -l)"
[ -s "$W/make.stderr" ] && { echo "  make stderr:"; sort "$W/make.stderr" | uniq -c | head -3 | cut -c1-160; }
rm -rf "$W"
echo "end $(date '+%F %H:%M:%S')"
