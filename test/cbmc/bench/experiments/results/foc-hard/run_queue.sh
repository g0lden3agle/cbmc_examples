#!/usr/bin/env bash
# FOC (X2C FiP32 / Q31 field-oriented control, cbmc_examples phases A+B) hard benchmarks:
#   foc_10_step_modes (stock cbmc + MiniSat: out of memory at 2 GB), foc_10b_step_idq (TO at 900 s),
#   foc_11_step_invpark_clarke (854 s of 900).
# Configs A (fork binary, eager = upstream code path, MiniSat), Ap-cad / Ax-cad (prototype, eager, CaDiCaL 3.0.0,
# without / with --share-float-ops v5), D (fork + lazy congruence, --refine-dyadic), Ruc (prototype,
# --refine-arithmetic --refine-congruence). 900 s, -j2, -m 2000. Scott approved 2026-12-18.
# 1. As committed (FOC_MUL_UF=1: products and quotients abstracted by the proofs' own UF tables).
# 2. Real arithmetic (run_bench --foc-real-arith, FOC_MUL_UF=0): the same proofs with real * and /, i.e. without the
#    hand abstraction the methods under test are meant to automate (Scott 2026-12-18: refactoring FOC is fine).
# Gotos built beforehand (make goto, both variants), hence --no-goto.
# Start by hand after results/share-float-ops/run_queue3.sh has finished and cbmc_examples is pulled.
set -u
UP=$HOME/cbmc-dyadic-upstream; R=$UP/results/foc-hard
cd "$HOME/cbmc_examples/test/cbmc/bench"
if pgrep -f "share-float-ops/run_queue3.sh" >/dev/null; then echo "sharing queue still running" >&2; exit 1; fi
echo "start $(date '+%F %H:%M') cbmc_examples $(git rev-parse --short HEAD)"
P='foc_10_step_modes,foc_10b_step_idq,foc_11_step_invpark_clarke'
C=A,Ap-cad,Ax-cad,D,Ruc
echo "uf start $(date '+%F %H:%M')"
./run_bench.py -c $C -p "$P" -t 900 -j 2 -m 2000 --no-goto \
  -o "$R/results-uf.json" --markdown "$R/results-uf.md" --logdir "$R/logs-uf"
echo "real start $(date '+%F %H:%M')"
./run_bench.py --foc-real-arith -c $C -p "$P" -t 900 -j 2 -m 2000 --no-goto \
  -o "$R/results-real.json" --markdown "$R/results-real.md" --logdir "$R/logs-real"
echo "end $(date '+%F %H:%M')"
