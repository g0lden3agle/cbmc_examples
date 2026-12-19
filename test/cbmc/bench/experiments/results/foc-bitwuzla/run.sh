#!/usr/bin/env bash
# E2 (overnight 2026-12-18): bit-precise Bitwuzla (CBMC Boolector mode; Bzb = abstraction module on, the default,
# Bzbn = --no-abstraction) on the 3 hard FOC proofs, with the proofs' UF abstraction and with real * and /, plus
# foc_02l_mul_commutes (a*b == b*a, int32). Bitwuzla's abstraction (Niemetz, Preiner, Zohar, CAV 2024) abstracts
# bit-vector mul/div of >= 33 bits: exactly FOC's 64-bit products.
# NOTE: in Boolector mode CBMC cannot parse Bitwuzla's model, so a SAT answer (counterexample) shows up as ERROR.
R=$HOME/cbmc-dyadic-upstream/results/foc-bitwuzla
set -u
UP=$HOME/cbmc-dyadic-upstream
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"   # /tmp is a RAM tmpfs; SMT runs write big files
B=$HOME/cbmc_examples/test/cbmc/bench; cd "$B"
PROTO=$HOME/cbmc-bench/refine-congruence
echo "start $(date "+%F %H:%M") cbmc_examples $(git rev-parse --short HEAD), prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12)"
P='foc_10_step_modes,foc_10b_step_idq,foc_11_step_invpark_clarke'
echo "uf start $(date '+%F %H:%M')"
./run_bench.py -c Bzb,Bzbn -p "$P,foc_02l_mul_commutes" -t 900 -j 2 -m 2000 \
  -o "$R/results-uf.json" --markdown "$R/results-uf.md" --logdir "$R/logs-uf"
rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
echo "real start $(date '+%F %H:%M')"
./run_bench.py --foc-real-arith -c Bzb,Bzbn -p "$P" -t 900 -j 2 -m 2000 \
  -o "$R/results-real.json" --markdown "$R/results-real.md" --logdir "$R/logs-real"
rm -f "$TMPDIR"/smt2_dec_* 2>/dev/null
echo "end $(date '+%F %H:%M')"
