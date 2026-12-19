# Overnight 2026-12-18/19: summary (overnight agent)

All seven planned experiments ran (E1–E7, 2026-12-18 20:28 to 2026-12-19 04:04), plus three unplanned follow-ups (to 06:52); nothing was skipped. **No counterexample anywhere.** The one suspicious ERROR was Bitwuzla dying of `std::bad_alloc` at 2 GB, reproduced by hand ([diag](../results/foc-bitwuzla/diag/)). Headlines:
- v6's commutative sharing proves `a*b == b*a` in 0.1 s (TO without it) but leaves every real benchmark unchanged.
- Without the hand UF abstraction, 14 of 20 FOC cone proofs are proved at 900 s (Ruc-cad 13). The other 6 time out with Ruc-cad, Ax-cad and Bitwuzla.
- The NaN-tolerant EKF is proved (D-cad, 1956 s).
- The committed D/D-cad times came from `-j 3` runs and are up to 1.9× slower than at `-j2`.

Single runs unless stated, `-j2`, one machine.

**Ran:**
- E1 [ruc-cadical](../results/ruc-cadical/README.md): Ruc-cad proves 7/10, the same 7 as Ruc; math blocks 102 s → 1 s. The gap to the fork is not the SAT solver.
- E2 [foc-bitwuzla](../results/foc-bitwuzla/README.md): Bitwuzla proves 0/6 of the real-arithmetic FOC proofs; `a*b == b*a` takes 0.07 s. One cell (foc_10b UF, Bzbn) was lost to a `make` race and was not rerun (Q1).
- E3 [share-regression-full](../results/share-regression-full/README.md): 1,007 CORE tests give identical exit codes with and without `--share-float-ops`. But sharing fires in only 68 of them, and never on float arithmetic.
- E4 [share-commutative](../results/share-commutative/README.md), [patch v6](../patches/refine-congruence-prototype-v6.patch): foc_02l TO → 0.1 s. Hard FOC and UAV CNFs are identical to v5, and in the 20 FOC cone proofs the normalisation found no shares that v5 would miss. The differential is clean. The `_Float16` mul order check times out even with CaDiCaL (900 s) and with a fixed rounding mode.
- E5 [foc-real-sweep](../results/foc-real-sweep/README.md), real `*` and `/`:
  - At 300 s: Ap-cad 3/20, Ax-cad 7, Bzb 8, Ruc-cad 11.
  - At 900 s: [Ruc-cad](../results/foc-real-sweep/ruc-cad-900/README.md) adds 10a and 12a; [Ax-cad and Bzb](../results/foc-real-sweep/others-900/README.md) prove none of the remaining 6.
- E6 [nan-tolerant-ekf](../results/nan-tolerant-ekf/README.md): D-cad ✓ 1956 s, D TO at 3600 s.
- E7 [repeats](../results/repeats/README.md): 76 reruns with no flips; rep 2 vs rep 3 within ±4%.

**Changed earlier conclusions** (dated notes added, nothing rewritten):
- `-j 3` D/D-cad times in [refine-congruence](../results/refine-congruence/README.md), [ruc-cadical](../results/ruc-cadical/README.md) and [nan-tolerant](../results/nan-tolerant/README.md) (finding 6). For example, D lateral is 101–103 s against Ruc's 105 s, not 178 s against 115 s.
- nan-tolerant finding 5 (EKF open) is closed.
- [share-float-ops](../results/share-float-ops/README.md) finding 2 is formula sensitivity, not run noise.
- [foc-real-sweep](../results/foc-real-sweep/README.md) finding 1: the abstraction is needed for 6 proofs, not 8.

**Questions for Scott:** *(answered 2026-12-19 08:38: "go with your recommendations on all six"; what that means and what was done is in LOG.md, 2026-12-19 morning)*
1. FOC `make` race (every `make` rewrites `uf_gen/`): fix with a lock in run_bench, have `foc_uf_gen.sh` write to a temp dir and rename, or leave it?
2. CBMC reports a crashed SMT solver as a silent ERROR. Draft an upstream issue for `smt2_dec`?
3. PR1b: include v6's commutative normalisation (sound, small, no benchmark gain), or keep v5's scope?
4. NaN-tolerant column for the paper: 10/10 with EKF at 3600 s, or 9/10 at a uniform 900 s?
5. Paper timings: rerun the committed D/D-cad benchmark at `-j2`, or quote it as `-j 3`?
6. May I write regression tests that share float operations for PR1b (E3 found none in the suite)?

**Housekeeping:**
- "Running now" is empty, and no processes of mine are left.
- The prototype is at v6 (uncommitted).
- The cbmc_examples working tree and `run_bench.py` are untouched.
- `tools/diff_regression.py` gained `--include-tagged-core` and `--exclude-tag`.
