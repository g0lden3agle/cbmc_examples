# X1: word-level polynomial normal form over Z_{2^w} (`--polynorm`)

**Question** (plan `~/change-of-bases-theory/cbmc-experiment-plan.md`, X1; survey C4, H6, H14, CS1). Does a *ring* normal form, which shares the circuits of terms that are equal as polynomials over Z_{2^w} in their atoms, close the classic multiplier identities, and does it find equalities that syntactic operand sorting (patch v6) misses in the real FOC/UAV proofs?

**Branch / commits.** `~/cbmc-exp`, `exp/basis-01-polynorm`: 71a3718dbf (normal form, hook in `boolbvt::convert_bv`, option, unit + regression tests) and 89a27ffbb7 (follow SSA definitions bound by `boolbv_set_equality_to_true`; `ite` with equal-normal-form branches; `defs` telemetry). Base `bench/dyadic-lazy-congruence` b9dcf50190 (= config D). Binary snapshot `~/cbmc-bench/exp-bins/x1/cbmc` (commit 89a27ffbb7, rebuilt 15:2x). Micro-tests: `regression/cbmc/basis_experiments/` on that branch (copy run from `~/cbmc-bench/exp-bins/x1-tests/`).

**What the normal form does.** Monomials over atoms with coefficients mod 2^w (degree ≤ 4, ≤ 256 monomials, else atom); `+ - * neg`, `shl` by constants, same-width casts, truncating casts (ring homomorphism Z_{2^w} → Z_{2^{w'}}), and extension atoms of wide-enough values. Atoms with normalized operands for deterministic operators (bitwise ops sorted, shifts, casts, `if`, float `+ - *` with a valid constant rounding mode, sorted for `+ *`); everything else (division/modulo, float division and typecasts, symbolic or invalid rounding modes, array/struct/byte operations) keyed by structural identity, exactly as `bv_cache`. SSA symbols are replaced by their recorded definition. Floats are never a ring. **K** = cache hits whose expression differs from the cached one even after following definitions and v6-style sorting of a top-level commutative operator's operands (an upper bound on hits v6 would miss).

**Soundness checks (all passed before any benchmark).** Catch2 `[polynorm]`: 7 cases / 216 assertions (random differential on 160 trees × 200 assignments; key soundness with > 50 groups of structurally different equal-key terms; SSA chains); `basis_experiments` 16/16; `regression/cbmc/dyadic_refinement` 36/36 on the snapshot (and 36/36 with `--polynorm` added); 180 arithmetic/float/cast tests of `regression/cbmc` with `--polynorm`. Flag-off invariance: XD from the x1 binary identical to x0/D on uav_02/04/10 ([invariance.md](invariance.md), CNF sizes, statistics, uav_02 trajectory).

## Micro-tests (120 s, -j1; [micro/results.md](micro/results.md), [micro/logs/](micro/logs/))

Commands: `CBMC_EXP=~/cbmc-bench/exp-bins/x0/cbmc theory/run_micro.py -d ~/cbmc-bench/exp-bins/x1-tests/basis_experiments -k <tests> -c XA,XD,Bzb -t 120 -j 1 -o experiments/results/x1-polynorm/micro` (baselines, x0 binary = x1 with the flag off), then the same with `CBMC_EXP=~/cbmc-bench/exp-bins/x1/cbmc` and `-c XA-poly,XD-poly` ([run-poly.out](run-poly.out), [micro-baseline.out](micro-baseline.out)). Cells: verdict, wall time, CNF before the first SAT call.

| test | expect | XA (eager) | XD (dyadic) | Bzb (Bitwuzla) | XA-poly | XD-poly | polynorm hits (K) |
|---|---|---|---|---|---|---|---|
| mul_comm_64 (= foc_02l) | ✓ | TO | ✓ 0.1 s | ✓ 0.1 s | ✓ 0.1 s | ✓ 0.1 s | 1 (0) |
| distrib_u32 `a*(b+c)` | ✓ | TO | TO | ✓ 0.1 s | ✓ 0.1 s | ✓ 0.1 s | 1 (1) |
| assoc_u32 (permuted) | ✓ | TO | TO | ✓ 0.2 s | ✓ 0.1 s | ✓ 0.1 s | 1 (0) |
| binomial_u16 | ✓ | TO | TO | ✓ 0.1 s | ✓ 0.1 s | ✓ 0.1 s | 1 (1) |
| trunc_hom (+ distributivity) | ✓ | TO | TO | ✓ 0.1 s | ✓ 0.1 s | ✓ 0.1 s | 1 (1) |
| float_mul_comm (RNE, bitwise) | ✓ | TO | ✓ 0.1 s | ✓ 0.1 s | ✓ 0.1 s | ✓ 0.1 s | 1 (0) |
| ssa_binomial (through SSA intermediates) | ✓ | TO | TO | **TO** | ✓ 0.1 s | ✓ 0.1 s | 1–3 (1–3) |
| mul_comm_mutant | ✗ | ✗ 0.1 s | ✗ 0.1 s | ✗* | ✗ 0.1 s | ✗ 0.1 s | |
| distrib_mutant | ✗ | ✗ 0.1 s | ✗ 0.1 s | ✗* | ✗ 0.1 s | ✗ 0.1 s | |
| **float_assoc_mutant** (soundness control) | ✗ | ✗ 0.1 s | ✗ 0.3 s | ✗* | ✗ 0.1 s | ✗ 0.3 s | 0 |
| ssa_binomial_mutant | ✗ | ✗ 57 s | ✗ 45 s | ✗* | ✗ 4.7 s | ✗ 16 s | |

\* Bzb prints `ERROR` with "SMT2 solver returned non-Boolean value for variable B0": Boolector mode's sign of a `sat` answer whose model CBMC cannot parse (see `../foc-bitwuzla`), i.e. a counterexample exists, as expected.

Notes: the planned forms of `trunc_hom` and `assoc_u32` were already closed by CBMC's simplifier and were strengthened (comments in the .c files); XD proves the two commutativity tests through the fork's existing commutative congruence sharing (design record Task 6.3).

## Suite runs (300 s, -j2, 2000 MB; [foc9-real.md](foc9-real.md), [smoke.md](smoke.md), logs in [foc9-logs/](foc9-logs/), [smoke-logs/](smoke-logs/))

```bash
export CBMC_EXP=~/cbmc-bench/exp-bins/x1/cbmc
./run_bench.py --foc-real-arith -c XD,XD-poly -p foc_10_step_modes,foc_10b_step_idq,foc_11_step_invpark_clarke,foc_04_filters,foc_10d_step_clarke,foc_10f_step_park,foc_11a_step_invpark,foc_12c_step_qloop,foc_14_step_vlim -t 300 -j 2 -m 2000 -o $R/foc9-real.json ...
./run_bench.py -c XD-poly -p uav_02_math_blocks,uav_04_washout_block,uav_10_step_modes -t 300 -j 2 -m 2000 -o $R/smoke.json ...
```

FOC, real arithmetic (no hand UF abstraction). Archive columns: best of Ap-cad/Ax-cad/Ruc-cad/Bzb at 300 s from `../foc-real-sweep/results-real.json` (cones, 04) and of A/Ap-cad/Ax-cad/D/Ruc at 900 s from `../foc-hard/results-real.json` (10, 10b, 11); at 900 s the 6 cones are also TO for Ax-cad/Ruc-cad/Bzb (`../foc-real-sweep/others-900`, `ruc-cad-900`). D was never run on the cones in the archive.

| proof | archive best | XD | XD-poly | CNF XD → XD-poly (vars / clauses) | polynorm: terms, hits (K), atoms, defs |
|---|---|---|---|---|---|
| foc_04_filters | TO | TO | TO | 42,497 / 253,592 → 38,168 / 227,950 | 3947, 6 (**4**), 69, 130 |
| foc_10_step_modes | TO (900 s) | TO | TO | 149,749 / 868,891 → 145,548 / 844,138 | 4964, 18 (**12**), 460, 534 |
| foc_10b_step_idq | TO (900 s) | TO | TO | 77,597 / 526,288 (same) | 4587, 10 (**7**), 259, 375 |
| foc_10d_step_clarke | TO | TO | TO | 27,544 / 90,779 (same) | 225, 2 (0), 78, 102 |
| **foc_10f_step_park** | **TO** (also at 900 s) | **✓ 3 s** | ✓ 2 s | 22,316 / 55,634 (same) | 254, 0 (0), 108, 110 |
| foc_11_step_invpark_clarke | TO (900 s) | TO | TO | 27,614 / 84,518 (same) | 293, 2 (0), 121, 182 |
| foc_11a_step_invpark | TO | TO | TO | 19,141 / 44,882 (same) | 240, 0 (0), 94, 112 |
| foc_12c_step_qloop | TO | TO | TO | 30,449 / 101,872 → 28,373 / 89,396 | 293, 4 (**2**), 119, 177 |
| foc_14_step_vlim | TO | TO | TO | 22,274 / 76,623 → 22,212 / 76,406 | 644, 6 (**5**), 103, 123 |

UAV smoke with XD-poly: uav_04 ✓ 0 s (hits 3, K 2), uav_10 ✓ 68 s (hits 0), uav_02 TO 300 s (hits 0) — same verdicts as XD/D (`../x0-invariance`); first CNF identical on uav_02 and uav_10 and on uav_04.

**foc_10f_step_park under D (XD) is a new result, not a polynorm one.** Both XD and XD-poly prove it in 2–3 s with 7 lazy-congruence lemmas (`Dyadic MRA ops: int=8, float=9, … lazy_congruence_lemmas=7`), 4 of 4 assertions. Non-vacuity: the mutant `q31_mul(in.alpha, sc.cos)` → `q31_mul(in.alpha, sc.sin)` in `hand-code/foc/foc_transforms.c` (via `foc_mutant_proof.sh` with `FOC_MUL_UF=0 FOC_CBMC=<x1> FOC_SOLVER_FLAGS=--refine-dyadic`) FAILS in 4.8 s on assertions 1 and 3 ([mutant/](mutant/)); hand code restored and the proof's `gotos-real/` removed afterwards. This matches X5 (`../x5-relation-mining`): Park multiplies the same operand pairs **in the same order** on both sides, which is exactly what D's lazy congruence can relate; invpark, vlim and qloop contain commuted products, which D's operand-ordered key cannot (→ X1b).

## Gate

- **K > 0 on 5 FOC proofs** (foc_04: 4, foc_10: 12, foc_10b: 7, foc_12c: 2, foc_14: 5), with CNF reductions of up to 12% clauses (foc_12c) ⇒ plan says **go to X2**.
- **No FOC/UAV proof flips because of polynorm.** The one flip (foc_10f) is D's lazy congruence, present in both configs.
- Not yet known: *what* the K hits are (ring identities of real signals, or incidental ones such as re-derived constants / conversions). The telemetry counts them only; X2 will add a debug listing of K hits.
- **The micro-test result stands on its own**: an eager CBMC flag that closes commutativity, associativity, distributivity, binomial expansion and truncation homomorphisms in 0.1 s each, where eager and dyadic CBMC time out, and that closes an SSA-intermediate binomial on which Bitwuzla times out. Candidate for upstreaming alongside PR1b.

## For the survey

H14 moves from **[Partial]** to **[Local evidence], mixed**: a ring normal form modulo SSA definitions is sound, cheap (< 5k terms on the largest FOC formula), closes every textbook multiplier miter instantly (C4 confirmed at word level, including one Bitwuzla misses), and does find K > 0 non-syntactic equalities in 5 of 9 hard FOC proofs, but those shrink the CNF by at most ~12% and flip no proof. Together with X5 the picture for FOC is: the equalities the proofs need are congruence-level (same operand pairs, sometimes commuted, behind different INT32_MIN fix-ups), not ring identities; lazy congruence (D) already proves one more cone (Park, 3 s) than any archived configuration, and the commuted-operand gap is the next thing to close (X1b).
