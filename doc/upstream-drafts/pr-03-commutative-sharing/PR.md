# Draft PR (PR1c): commutative operand normalisation in the eager sharing cache

*Draft, not opened. Updated 2026-12-20 with the X6 exhaustive check. Code: patch v6, `~/cbmc-dyadic-upstream/patches/refine-congruence-prototype-v6.patch` (on top of PR1b = patch v5). Per `~/cbmc-dyadic-upstream/docs/pr-plan.md`, PR1c is offered only after PR1b, and only if reviewers ask for it or a case study needs it. This draft collects the evidence so the float argument is ready when that happens.*

## Title

Share circuits of commuted integer and float `+`/`*` operations

## Body

PR1b's sharing cache keys an operation on its operand literals in the order given, so `a*b` and `b*a` get two multipliers, and proving them equal is a multiplier-commutativity miter, a known hard case for CDCL. This PR sorts the operands of integer `+`/`*` and float `+`/`*` (the rounding-mode operand stays in place) before the cache lookup. On a miss the circuit is built in the original order and stored under the sorted key.

**Soundness.** For integers, `+` and `*` in Z/2^n are commutative functions of the bit vectors. For floats the claim is narrower: for every valid constant rounding mode, `float_utilst::add_sub(x,y)` and `float_utilst::mul(x,y)` produce, bit for bit, the same function of (x,y) as of (y,x). NaN results are included, because `pack` canonicalises them. There is a line-by-line argument from `float_utils.cpp` (results/share-commutative/README.md, "Why the normalisation is sound"), and it is now **machine-checked exhaustively for `_Float16` multiplication**:

| check | what | result |
|---|---|---|
| X6 (2026-12-19) | records the CNF that `float_utilst::mul` emits for binary16 (same `set_rounding_mode` + `mul` path as `boolbvt`); evaluates it by 256-way bit-parallel unit propagation on **all 2^32 ordered operand pairs** (the x ≤ y half of the pair space, 2,155,872,256 pairs, checked both ways), per rounding mode; per pair it checks that the CNF defines a total function and that f(x,y) = f(y,x) bit for bit | **0 mismatches, 0 non-functional pairs in each of the 5 rounding modes** (407–526 s per mode, one core); validated against `ieee_floatt` on 100,096 random pairs per mode and against a planted asymmetry, which was caught after 512 pairs |
| SAT miter (2026-12-19, earlier) | `_Float16` `a*b` vs `b*a`, nondeterministic or fixed rounding mode, MiniSat and CaDiCaL | timeout 170–900 s on every variant (CNF only ~2k variables), which is why the exhaustive check was needed |
| SAT miter, `+` | float32 and float64 `a+b` vs `b+a`, nondeterministic rounding mode | ✓ 221 s |

The binary16 result covers the generator, not just one format. `float_utilst::mul` is the same code for every format: a double-width `unsigned_multiplier` of the significands, `e1 + e2 + 1`, sign XOR, and symmetric special-case flags. The exhaustive check shows that this code, combined with `rounder` and `pack`, is symmetric for one concrete instance. The line-by-line argument covers the width-parametric parts.

Evidence files: `cbmc_examples/test/cbmc/bench/experiments/results/x6-fmul-symmetry/README.md` and `exhaustive.out`. Test code: `unit/solvers/floatbv/fmul_symmetry.cpp` on branch `exp/basis-06-fmul-symmetry` (17010f683d) of the experiment fork. It could go upstream as a `[.][exhaustive]` hidden unit test: `FMUL_RM=<m> unit "[exhaustive]"` takes about 8 min per mode, and the default random part runs in seconds.

**Where it helps** (single runs):
- `x*y` vs `y*x` (int64 product of int32s, as in the FOC suite's `foc_02l`): timeout → 0.1 s.
- Float `a*b` bitwise vs `b*a`: timeout → 0.1 s.
- Not on the X2C/FOC benchmarks: their CNFs are identical to PR1b's because they contain no commuted duplicates. The multiplier-identity micro-tests of the change-of-basis experiments (results/x1-polynorm) show where order-sensitive keys lose: commutativity is the one identity that operand sorting closes. Distributivity and associativity need a ring normal form (see "Related").

**Related evidence from the same study:**
- **Refinement mode (X1b).** In `--refine-dyadic`, lazy congruence lemmas compared operands in order. Allowing the crosswise pairing (a₀=b₁ ∧ a₁=b₀ ⇒ r_a = r_b) is sound for the same reason, and the float part relies on the same X6 result.
- **Ring normal form (X1).** A word-level polynomial normal form (`--polynorm`) subsumes this normalisation for integers. On the real FOC proofs it finds up to 12 structurally distinct equal terms beyond what v6 finds, but changes no verdict. It is a separate, larger candidate.

## Status of the draft

- [x] Soundness argument (README) plus an exhaustive machine check for binary16 `mul` in all five rounding modes.
- [x] Unit controls, the 87-test differential, and the six PR1b regression tests pass on v6 (results/share-commutative, results/pr1b-regression-tests).
- [ ] The full CORE suite (E3) was run on v5, not v6.
- [ ] A benchmark where it matters: none in X2C or FOC. The case for PR1c stays "small, sound, closes `a*b == b*a`".
- [ ] Rebase on PR1b once that is reviewed; clang-format; a regression test with swapped operands (`share-float-ops-commuted`).
