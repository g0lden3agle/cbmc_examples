# X1b: lazy congruence across commuted operands (`--dyadic-lazy-commutative`)

**Question** (added to the plan by Scott on 2026-12-19, after X1/X5; survey H14, CS1, CS4). Config D's lazy (witness-driven) congruence lemma compares two approximations of the same operator operand by operand, in order: `(a₀=b₀ ∧ a₁=b₁ ∧ rm_a=rm_b) ⇒ r_a=r_b`. X5 found that hand code and the X2C model multiply the *same operand pairs* in the hard FOC cones, and that four of those products are *commuted* (`q31_mul(sc.sin, in.d)` vs `Mult(d, sin)`). Does it help to also emit the crosswise lemma, `(a₀=b₁ ∧ a₁=b₀ ∧ rm_a=rm_b) ⇒ r_a=r_b`, for commutative operators?

**Branch / commit.** `~/cbmc-exp`, `exp/basis-01b-lazy-commutative` 763a09cbf3, stacked on X3 → X6 → X1 → b9dcf50190 (= D). Changes: `bv_refinement_loop.cpp` (+84/−6, `is_lazy_commutative()`, separate `lazy_commutative_pairs` dedup set), `bv_refinement.h`, `solver_factory`. Commutative operators: integer `mult`/`plus` and float `floatbv_mult`/`floatbv_plus` with rounding mode 0..4. For floats the lemma is sound because CBMC's `+`/`*` circuits are symmetric as bit functions: exhaustively for binary16 `*` (X6, all 5 modes), by the field-by-field argument in `../share-commutative/README.md`, and by the float32/float64 `+` SAT miter there. Telemetry: `, lazy_commutative_lemmas=N` appended to the `Dyadic MRA ops` line only when the flag is on. Binary snapshot `~/cbmc-bench/exp-bins/x1b/` (cbmc, unit; COMMIT file).

**Soundness checks (all before benchmarks; re-run by the orchestrator on the snapshot, 2026-12-20).**
- Unit tests: `[dyadic_lazy_comm]` 2 cases, 418 assertions; `[polynorm]` 216; `[dyadic_lsb]` 2,631,630.
- Regression suites: `regression/cbmc/basis_experiments` all pass; `regression/cbmc/dyadic_refinement` 36/36 without the flag and 36/36 with `--dyadic-lazy-commutative`.
- **Flag-off invariance.** XD on x1b gives the same CNF, iteration and `Dyadic MRA ops` lines as x0/D on uav_04 and uav_10 ([invariance.md](invariance.md)). With the flag (XD-comm), the same CNF and iterations on both ([smoke.md](smoke.md); uav_10 takes 92 s vs 60 s with the same CNF trajectory, under 2×, noise).

**Commands.** [../../../theory/x1b_queue.sh](../../../theory/x1b_queue.sh) ([run.out](run.out)) and [../../../theory/x1b_mutants.sh](../../../theory/x1b_mutants.sh) ([mutants.out](mutants.out)), with `CBMC_EXP`/`FOC_CBMC` = x1b snapshot, `TMPDIR` on disk, 2000 MB. 2026-12-20 14:06–14:36.

## Micro-tests (120 s, -j2; [micro/results.md](micro/results.md))

| test | expect | XD (D) | XD-comm | Bzb (Bitwuzla) |
|---|---|---|---|---|
| lazy_comm_int (int `a*b` vs `y*x` through different symbols) | ✓ | TO | **✓ 0.1 s** | ✓ 0.1 s |
| lazy_comm_float (float `*`, RNE, bitwise) | ✓ | TO | **✓ 0.1 s** | ✓ 0.2 s |
| lazy_comm_q31 (Q31 `(int64)a*b>>31`, commuted) | ✓ | TO | **✓ 0.2 s** | ✓ 0.1 s |
| lazy_comm_int_mutant | ✗ | ✗ 0.2 s | ✗ 0.7 s | ✗* |
| lazy_comm_float_mutant | ✗ | ✗ 0.2 s | ✗ 0.2 s | ✗* |

\* Bzb `ERROR` is Boolector mode's unparseable `sat`, i.e. the expected counterexample. The first micro run is kept in [micro-invalid-flag-not-stripped/](micro-invalid-flag-not-stripped/) but **is not valid**. The runner did not strip `--dyadic-lazy-commutative` from the `.desc` line, so "XD" ran with the flag, and Bzb rejected the unknown option. The runner was fixed (`theory/run_micro.py` `CONFIG_FLAGS`) and the run repeated; the table above is from the repeat.

## theory-foc9, real arithmetic (300 s, -j2; [foc9-real.md](foc9-real.md), [foc9-logs/](foc9-logs/))

Baselines from the same suite and timeout: XD and XD-poly from [../x1-polynorm](../x1-polynorm/README.md) (x1 binary, flag-off identical to D), XD-lsb from [../x3-lsb-cells](../x3-lsb-cells/README.md). Archive (Ap, Ax, Ruc-cad, Bzb at 300 and 900 s): every one of these cones times out with real multiplication (`../foc-hard`, `../foc-real-sweep`, `../x5-relation-mining`).

| proof (hand-abstraction cone?) | XD | XD-poly | XD-lsb | **XD-comm** | XD-comm telemetry |
|---|---|---|---|---|---|
| foc_10f_step_park (yes) | ✓ 3 s | ✓ 2 s | ✓ 37 s | **✓ 2 s** | 7 lazy, 0 commutative lemmas, 0 fallbacks |
| **foc_11a_step_invpark** (yes) | TO | TO | TO | **✓ 2 s** | 2 lazy + **2 commutative** lemmas, 0 fallbacks, 4 iterations |
| **foc_14_step_vlim** (yes) | TO | TO | TO | **✓ 4 s** | 5 lazy + **1 commutative** lemma, 2 congruence hits, 119 cells, 0 fallbacks, 23 iterations |
| foc_12c_step_qloop (yes) | TO | TO | TO | TO | |
| foc_04_filters (yes) | TO | TO | TO | TO | |
| foc_10d_step_clarke (yes) | TO | TO | TO | TO | |
| foc_10, 10b, 11 (composite) | TO | TO | TO | TO | |

**Non-vacuity of the two new proofs** ([mutants.out](mutants.out), logs in [mutants/](mutants/); `foc_mutant_proof.sh` with `FOC_MUL_UF=0`, `FOC_SOLVER_FLAGS="--refine-dyadic --dyadic-lazy-commutative"`; hand code restored and verified identical after each run, `gotos-real/` removed):

| mutant of `hand-code/foc` | proof | expect | result |
|---|---|---|---|
| `foc_inv_park`: `q31_mul(sc.cos, in.q)` → `q31_mul(sc.sin, in.q)` | 11a | FAIL | **FAIL** 5.2 s (assertion 2, `bm_beta`) |
| `foc_inv_park`: `q31_mul(sc.sin, in.d)` → `q31_mul(sc.sin, in.q)` | 11a | FAIL | **FAIL** 4.5 s (assertion 2) |
| `foc_inv_park`: `q31_mul(sc.sin, in.d)` → `q31_mul(in.d, sc.sin)` (commuted, same function) | 11a | PASS | **PASS** 3.8 s |
| `foc_limit_voltage`: `q31_mul(factor, v.q)` → `q31_mul(factor, v.d)` | 14 | FAIL | **FAIL** 17.2 s (assertion 2, `bvq_l`) |
| `foc_limit_voltage`: `q31_hypot(v.d, v.q)` → `q31_hypot(v.d, v.d)` | 14 | FAIL | **FAIL** (assertions 1 and 2) |
| `foc_limit_voltage`: `q31_mul(factor, v.q)` → `q31_mul(v.q, factor)` (commuted, same function) | 14 | PASS | **PASS** 4.1 s |

## Gate / verdict: **success — two hand-abstraction cones flip to real arithmetic**

With D's lazy congruence plus the crosswise lemma, three of the six FOC cones that until now needed the hand UF abstraction of multiplication are proved with **real** Q31 multiplication in 2–4 s: Park (D alone, found in X1), inverse Park and the voltage limit (X1b). Each new proof needed 1–2 commutative lemmas, which is exactly the commuted products X5 listed. The remaining three cones (qloop, filters, clarke) and the composite proofs still time out at 300 s. X5 shows that their differences are not about operand order: the `INT32_MIN` fix-ups, the PI integrator's coupled state, and a different syntactic form of the integrator term.

## For the survey
CS4 / H14: the missing piece for invpark and vlim was not algebra but **operand order inside congruence**. D's lazy Ackermann lemmas already get the operand equalities from witnesses; once the lemma may also pair operands crosswise, the two implementations' commuted products are merged and both cones fall in seconds. This is the minimal "AC-normalization per e-class" of H14, restricted to commutativity and found lazily, and it is enough for 2 of the 6 cones. The float version rests on the X6 exhaustive symmetry result. The polynomial normal form (X1), which also has associativity and distributivity, did *not* flip these cones (XD-poly TO). On this corpus, congruence modulo commutativity is the step that pays.
