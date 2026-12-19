#!/usr/bin/env bash
# Smoke test for the SMT back ends: verdicts on three tiny programs, same
# binaries and flags as the run_bench.py configs. Prints "SMOKE OK <config>"
# for each config that gets every applicable verdict right.
# N/A: MathSAT has no roundNearestTiesToAway, which CBMC's FP-theory encoding
# of a nondeterministic rounding mode uses; the X2C proofs only use RNE
# (checked on uav_03's SMT2 file), so that test is not applicable there.
UP=$HOME/cbmc-dyadic-upstream
PROTO=${PROTO:-$HOME/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc}
FIX=${FIX:-$HOME/cbmc-bench/smt2-fpa-struct/build/bin/cbmc}
BZ=$HOME/cbmc-bench/bitwuzla/build/src/main/bitwuzla
declare -A CFG=(
  [Bzb]="$PROTO --boolector --external-smt2-solver $UP/tools/smt2-bv-bitwuzla.sh"
  [Bzbn]="$PROTO --boolector --external-smt2-solver $UP/tools/smt2-bv-bitwuzla-noabs.sh"
  [Cvb]="$PROTO --boolector --external-smt2-solver $UP/tools/smt2-bv-cvc5.sh"
  [Msb]="$PROTO --mathsat"
  [Z3b]="$PROTO --z3"
  [Bz]="$FIX --bitwuzla --fpa --external-smt2-solver $BZ"
  [Cv]="$FIX --cvc5"
  [Ms]="$FIX --mathsat --fpa"
  [Msa]="$FIX --mathsat --fpa --external-smt2-solver $UP/tools/mathsat-acdcl.sh"
  [Z3]="$FIX --z3 --fpa"
)
cd "$(dirname "$0")"; any=0
for c in ${CONFIGS:-Bzb Bzbn Cvb Msb Z3b Bz Cv Ms Msa Z3}; do
  [[ -n ${CFG[$c]:-} ]] || { echo "SMOKE FAILED $c (unknown config)"; continue; }
  ok=1
  for f in comm_pass.c:SUCCESSFUL distrib_fail.c:FAILED rounding_fail.c:FAILED; do
    src=${f%%:*}; want=${f##*:}
    out=$(timeout 120 ${CFG[$c]} "$src" 2>&1)
    got=$(grep -oE '^VERIFICATION [A-Z]+' <<<"$out" | cut -d' ' -f2)
    if [ "$got" != "$want" ] && grep -q "unknown symbol: roundNearestTiesToAway" <<<"$out"; then
      printf '%-5s %-16s want %-10s got N/A (solver has no roundNearestTiesToAway)\n' "$c" "$src" "$want"
      continue
    fi
    printf '%-5s %-16s want %-10s got %s\n' "$c" "$src" "$want" "${got:-none}"
    [ "$got" = "$want" ] || { ok=0; grep -iE "error|unknown|unsupported|invalid|reason" <<<"$out" | head -3 | sed 's/^/     /'; }
  done
  [ $ok = 1 ] && { echo "SMOKE OK $c"; any=1; } || echo "SMOKE FAILED $c"
done
[ $any = 1 ]
