#!/usr/bin/env bash
# E2 diagnosis (overnight agent, 2026-12-18 22:03-22:05): why foc_10_step_modes (UF) is ERROR with Bzb/Bzbn.
# 1. The same cbmc command as logs-uf/foc_10_step_modes/Bzb.log, with --outfile instead of the external solver:
#    writes the SMT2 problem CBMC hands to Bitwuzla (cbmc-outfile.log; problem gzipped next to this file).
# 2. Bitwuzla on it exactly as tools/smt2-bv-bitwuzla.sh calls it, under the same 2 GB address-space limit,
#    keeping its stderr (bzla.stderr), which CBMC does not show.
export TMPDIR=$HOME/cbmc-bench/tmp-smt2
cd "$TMPDIR/e2diag"
( ulimit -v 2000000; /usr/bin/time -f "BENCH_TIME %e %M" timeout 300 \
  $HOME/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc --slice-formula --no-standard-checks --flush \
  --object-bits 8 --unwindset initRamTables.0:7,initTableStruct.0:3,foc_mul64.0:129,foc_div64.0:17,foc_fmul.0:17 \
  --unwind 1 --unwinding-assertions --boolector --outfile foc10.smt2 --verbosity 8 \
  $HOME/cbmc_examples/test/cbmc/proofs/foc_10_step_modes/gotos/foc_10_step_modes_harness.goto > cbmc-outfile.log 2>&1 )
# rc 0, BENCH_TIME 16.12 209916, foc10.smt2 12,189,729 bytes, one check-sat
( ulimit -v 2000000; /usr/bin/time -f "BENCH_TIME %e %M" timeout 300 \
  $HOME/cbmc-bench/bitwuzla/build/src/main/bitwuzla -m --print-model foc10.smt2 > bzla.stdout 2> bzla.stderr )
# rc 134 (SIGABRT), stdout empty, stderr: std::bad_alloc, BENCH_TIME 24.24 1786932
