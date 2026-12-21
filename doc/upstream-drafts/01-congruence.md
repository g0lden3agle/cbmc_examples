<!--
Draft PR description. Status: skeleton (Claude, 2026-12-17).
Scope (decided by ../results/x2c-ablation): this PR goes first and targets the
existing --refine-arithmetic. Measured in ../results/refine-congruence with a
prototype (~/cbmc-bench/refine-congruence, patches/refine-congruence-prototype.patch):
X2C proofs 1/10 -> 7/10. The prototype is experiment code; the PR code still
needs the ablation flags, unit tests, docs and Scott's review.
Not to be opened without Scott's approval; patch to be reviewed by Scott first.
-->

# Functional-consistency lemmas for arithmetic refinement

Arithmetic refinement leaves expensive operations unconstrained and refines them on spurious models. Two approximations of the same operator can then disagree even when their operands are equal, and nothing in the formula says they may not. On equivalence (miter) problems this is the normal case: both implementations compute the same products and quotients, but through different circuits, so equal values sit on different literals. Each pair then has to be refined to the exact circuit and the SAT solver has to prove the two circuits equal, which is the hard part of a floating-point miter.

This PR adds two cheap ways to state functional consistency:

- **Structural sharing.** Approximations with the same operator, type, rounding-mode literals and operand literals (operands sorted for commutative operators) share one result.
- **Lazy Ackermannization.** In each spurious round, for each pair of approximations of the same operator whose operand values and rounding mode coincide in the model but whose results differ, add `(ops_a = ops_b ∧ rm_a = rm_b) ⇒ res_a = res_b`, once per pair. The lemmas are valid because each operator is a function of its operand bits and rounding mode (CBMC's NaNs are canonical, and `+`/`*` are commutative including signed zeros).

Both are enabled by a new option, `--refine-congruence` (prototype name; open question whether it should become the default under `--refine-arithmetic`). TODO: separate switches for the two mechanisms, for comparison.

## Performance

Measured so far (900 s timeout, one run each; MiniSat columns ../results/refine-congruence; CaDiCaL column ../results/ruc-cadical, added 2026-12-18 overnight):

| X2C equivalence obligation | `--refine-arithmetic` | `--refine-arithmetic --refine-congruence` | same, `--sat-solver cadical` |
|---|---|---|---|
| math blocks | timeout | 102 s | 1 s |
| PI block | timeout | 1 s | 1 s |
| washout filter | timeout | 0 s | 0 s |
| step: modes (no float work in the solver) | 68 s | 66 s | 64 s |
| step: filters | timeout | 64 s | 66 s |
| step: rudder | timeout | 64 s | 64 s |
| step: EKF | timeout | timeout | timeout |
| step: GPS | timeout | timeout | timeout |
| step: lateral | timeout | 115 s | 186 s |
| step: longitudinal | timeout | timeout | timeout |

With CaDiCaL the same 7 obligations are proved (math blocks 102 s → 1 s); GPS and longitudinal still time out, while the fork's `--refine-dyadic` with lazy congruence proves them with either SAT solver (../results/ruc-cadical).

Smoke tests: `x*y` vs `y*x` and a mux-duplicated formula, 0.03 s (both time out at 120 s without the flag); a distributivity miter that is false for floats still gives a counterexample. Regression differential on 51 float/arithmetic CORE tests: no verdict changes.

TODO:
- Same table split by mechanism (sharing only, lazy lemmas only).
- Fork regressions UC2 (`x + y == y + x`, 10 s → 0.04 s with structural sharing) and UC7 (copied product).
- Upstream regression suite: no verdict changes; time delta.

## Evidence update 2026-12-20: the lazy lemma should also pair commuted operands

*Added by the change-of-basis experiment run (`~/change-of-bases-theory/cbmc-experiment-log.md`, X1b). The data is from the dyadic fork; the same change has not yet been measured on the `--refine-congruence` prototype.*

The prototype's `add_congruence_lemmas` keys the model values in operand order (`op0_value, op1_value, op2_value`) and states `(a.op0 = b.op0 ∧ a.op1 = b.op1) ⇒ a.res = b.res`. When one implementation computes `x*y` and the other `y*x` from different symbols, the representative map never matches them, and structural sharing does not either, because the literals differ. On the X2C FOC cones this is the common case. Relation mining over 10,000 witnesses per cone (`results/x5-relation-mining`) found that the hand code and the model multiply the *same operand pairs*, four of them commuted.

The fork's lazy congruence (config D, the same lemma shape) was extended with the **crosswise lemma** for commutative operators: integer `*`/`+` and float `*`/`+` with a valid constant rounding mode. The extension sorts the two value operands in the key and emits `(a.op0 = b.op1 ∧ a.op1 = b.op0 ∧ rm_a = rm_b) ⇒ a.res = b.res` when the match is crosswise (`--dyadic-lazy-commutative`, `exp/basis-01b-lazy-commutative` 763a09cbf3, +84 lines). Results, single runs, 300 s, real Q31 multiplication (`cbmc_examples/test/cbmc/bench/experiments/results/x1b-lazy-commutative/README.md`):

| FOC cone (needed a hand UF abstraction of `*` until now) | D | D + crosswise lemma |
|---|---|---|
| inverse Park (`foc_11a`) | timeout | **✓ 2 s** (2 crosswise lemmas) |
| voltage limit (`foc_14`) | timeout | **✓ 4 s** (1 crosswise lemma) |
| Park (`foc_10f`) | ✓ 3 s | ✓ 2 s (0 crosswise lemmas) |
| qloop, filters, Clarke | timeout | timeout |

- **Soundness controls.** Operand mutants of both newly proved cones FAIL in 4–17 s, and commuted rewrites (the same function) PASS. Micro-tests `x*y` vs `y*x` through different symbols (int, float, Q31): timeout → 0.1 s, with their mutants FAILING. The fork's 36 dyadic regressions pass with and without the flag, and the flag-off CNFs are identical.
- **Why the float case is valid.** It needs `float_utilst::mul`/`add_sub` to be symmetric bit functions. That is machine-checked exhaustively for binary16 `*` in all five rounding modes (`results/x6-fmul-symmetry`: 0 mismatches over all 2³² operand pairs), and argued field by field for every format in `results/share-commutative`.

**Proposed change to this PR.** In the representative key, sort `(op0_value, op1_value)` for commutative operators. When the match is crosswise, emit the crosswise equalities. Dedup per pair as now. This costs one comparison per approximation, and the lemma is the same size. Before claiming numbers for `--refine-congruence` itself: port the change to the prototype (`~/cbmc-bench/refine-congruence`), and run X2C plus `foc_11a`/`foc_14` with real arithmetic under `--refine-arithmetic --refine-congruence` (MiniSat and CaDiCaL).

## Tests

TODO: unit tests (pairs share one approximation; lemma added once per pair; soundness on SAT and UNSAT instances with the simplifier on) and regression tests (`float_add_commutativity`, `uc7_copied_product` and mutants from the fork).

---

- [ ] Each commit message has a non-empty body, explaining why the change was made.
- [ ] Methods or procedures I have added are documented, following the guidelines provided in CODING_STANDARD.md.
- [ ] The feature or user visible behaviour I have added or modified has been documented in the User Guide in doc/cprover-manual/
- [ ] Regression or unit tests are included, or existing tests cover the modified code (in this case I have detailed which ones those are in the commit message).
- [ ] My commit message includes data points confirming performance improvements (if claimed).
- [ ] My PR is restricted to a single feature or bugfix.
- [ ] White-space or formatting changes outside the feature-related changed lines are in commits of their own.
