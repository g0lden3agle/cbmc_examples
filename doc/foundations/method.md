# The `--refine-dyadic` method in standard terms

Status: first draft (Claude, 2026-12-17). Source of truth for the implementation: `~/cbmc/doc/ADR/dyadic_mra_refinement.md` and the code at `9cfe6859de`, plus the lazy-congruence patch. Citations in [brackets] refer to [references.md](references.md).

## 1. Summary

`--refine-dyadic` is a counterexample-guided abstraction refinement (CEGAR) [CGJ+00] loop over CBMC's existing incremental bit-vector refinement (`bv_refinementt`, the machinery behind `--refine-arithmetic` [BKW09]). Expensive operations (integer `*` `/` `%`, IEEE-754 `+ - * / fma`, and body-less `<math.h>` calls) start out unconstrained. When a SAT model is spurious for an operation, the loop adds a **guarded enclosure lemma**:

> if the operands lie in box *C*, the result lies in [lo, hi] (or, for unary functions, between two lines)

where *C* is a box from an adaptive dyadic partition aligned with the operands' bit representation, and [lo, hi] is a sound enclosure computed on the host with outward rounding [MKC09]. Operations that need too many lemmas fall back to their exact circuit. Two congruence mechanisms (structural sharing, and lazy Ackermannization in the patch) enforce functional consistency between copies of the same operation.

The ADR describes this in wavelet / multi-resolution-analysis vocabulary [Mal89]. That is a useful intuition (the boxes are the supports of Haar scaling functions at varying levels), but nothing computes wavelet coefficients or uses orthogonality, so the upstream write-up should use the terms below. Mapping:

| ADR term | Standard term |
|---|---|
| dyadic cell, Haar scaling space V_j | box in an adaptive dyadic partition (a bit-prefix cube, or a comparator-encoded interval) |
| cell lemma, local detail W_j,k, split | guarded interval lemma; refining the partition by splitting a box |
| M=2 linear wavelet, Faber–Schauder envelope | piecewise-linear (secant/tangent) enclosure; incremental linearization [CGI+18] |
| circuit fallback | refinement to the exact bit-blasted operation |
| congruence sharing (`approx_cache`) | word-level structural hashing modulo commutativity |
| lazy congruence (patch) | lazy (dynamic) Ackermannization [Ack54, BCF+06] |

## 2. The refinement loop and its soundness

Let Φ be the bit-precise formula and Φ̂ the abstraction in which approximated operations have free results. The loop maintains Φ̂ ∧ L, where L is the set of lemmas added so far.

- **Every lemma is implied by the exact semantics** (Φ ⊨ ℓ for every ℓ ∈ L). Hence models(Φ) ⊆ models(Φ̂ ∧ L), and *UNSAT of the abstraction implies UNSAT of Φ*. This is the only property proofs (VERIFICATION SUCCESSFUL) rely on.
- **SAT answers are checked.** A model is accepted only if, for every approximated operation, the model's result equals concrete evaluation on the model's operand values (`check_SAT`). Then it is a model of Φ (for libm calls: of the libm model in §5).
- **Termination.** Each round either adds a lemma that excludes the current spurious model, or replaces an operation by its exact circuit. The partition of a finite bit-vector domain has finitely many boxes, congruence pairs are finite, and binary operations have split caps after which they go exact. Unary functions refine down to single-float boxes (also finite). So the loop terminates and the procedure is complete for the bit-precise semantics.

So the soundness obligations are local: **each enclosure must be correct** and **each guard must denote the box it claims**. §3–§6 state them per component.

Engineering choices that do not affect soundness: refinement in topological order (upstream operations first), under-approximation off by default (`--dyadic-underapprox` to enable), activation literals that switch off a box's lemmas once the operation goes exact, and keeping MiniSat's preprocessor on (all literals the loop reuses are frozen).

## 3. Boxes: an adaptive dyadic partition aligned with the encoding

- **Integers** (width w): fixing the top j bits selects an interval of width 2^(w−j). The sign bit is treated as the top bit, so a box never straddles the two's-complement wrap point.
- **IEEE-754**: fixing sign, exponent and the top k fraction bits selects a closed interval of floats (trailing bits from 00…0 to 11…1). The exponent indexes the binade, the fraction prefix a uniform subdivision of it. Zeros, infinities and NaN are separate classes with exact lemmas.
- A box guard is either a **conjunction of existing literals** (bit-prefix cube: no new gates) or, for the coarse "ladder" levels added in Phase 5, a **comparator-encoded closed interval** on the operand.
- A box is split by fixing more bits (default 3 per step); boxes are per operation and per operand, so precision is spent only where spurious models land.

The lemma's conclusion lo ≤ result ≤ hi uses only comparators (`bv_utils.rel`, `float_utils.rel`): O(w) clauses, versus O(p²) for a multiplier and the shifters and normalisers of an IEEE adder or multiplier [BSS19].

Obligation: the guard encodes exactly the box used to compute the enclosure.

## 4. Enclosures for arithmetic operations

For a box C = [a, b] × [c, d] (fixed signs, finite):

- x + y and x − y are monotone in each argument; x · y is bilinear; x / y is monotone in each argument on a box whose divisor interval excludes 0. So the real-valued extremes over C are attained at corners.
- IEEE-754 rounding is monotone (non-decreasing) in the exact value [IEEE19, MBD+18]. So for every rounding mode r: RD(min corner) ≤ fl_r(op(x, y)) ≤ RU(max corner). The fork evaluates corners with `ieee_floatt` under round-down and round-up, which is valid even when the rounding mode is symbolic.
- Integer `*` `/` `%`: exact bounds from interval arithmetic on `mp_integer`; if a product box could wrap, the box is split further or the operation goes exact.

Obligation: corner evaluation and directed rounding in `ieee_floatt` / `bv_arithmetict` are correct (they are existing, tested CBMC classes).

## 5. `<math.h>` functions

- **Lowering.** Under `--refine-dyadic` only, a call to a supported function **without a user-provided body** (`sin cos tan exp log sqrt atan asin acos` and their `f` variants, binary `atan2`, `hypot`) is rewritten before `link_to_library` into an application of an uninterpreted function `__CPROVER_dyadic_math_<fn>`; `fabs` becomes `abs`. `math.c` is untouched; user-defined bodies are never overridden.
- **Enclosures** on a 1-D box: monotone pieces are evaluated at the endpoints; `sin`/`cos` add ±1 when a critical point kπ/2 lies in the box; `tan` returns [−∞, +∞] if the box may contain a pole; `atan2` and `hypot` use component-wise monotonicity within one open quadrant; C99 Annex F special cases are exact.
- **Arithmetic used:** host `long double` (`std::sin` etc.), then widened outward by 8–32 `long double` ULPs (`pad_ld_outward`), then rounded outward to the target format.
- **Library model:** the target libm is assumed to return a value within ±u ULPs of the exact result (`--dyadic-libm-ulp u`, default 2); `sqrt` is exact (IEEE-754 requires correct rounding). Within the band the result is nondeterministic, so a counterexample may not reproduce on a particular libm.

Obligations and caveats:
- The host `long double` functions must be within the padding of the true value. True in practice for glibc on x86-64 (64-bit significand, errors of a few ULPs), but not guaranteed by any standard and weaker where `long double` is `double`. A rigorous alternative is MPFR or a correctly rounded library [SZG22].
- The ±u ULP band is an assumption about the *target* library and must be stated to users. glibc documents its measured errors per function; embedded libms can be worse.
- In the X2C case study none of this was exercised: the proofs model libm as uninterpreted functions with user-provided bodies, which equivalence needs (both sides call the same function).

## 6. Piecewise-linear enclosures (unary functions)

Applies to a box of one sign and one binade whose 0th-order output enclosure also lies in one sign and one binade. Write the input as x(u) = x₀ + u·Δx for the integer offset u ∈ [0, U] (literally the low bits of the operand) and the output fraction M_y(u).

- If f'' has constant sign on the box, the residual R(u) = g(u) − (q/16)·u is convex or concave. Its maximum (convex case) is at an endpoint; its minimum is bounded below by the intersection of the endpoint tangents (symmetric for concave). This is the secant/tangent construction of incremental linearization [CGI+18]; the enclosure width shrinks as O(h²·max|f''|) instead of O(h·max|f'|) for intervals.
- **The bit-level twist:** the slope q/16 is restricted to values with at most two set bits, so q·u is one or two shifts and an add. The lemma `c_lo ≤ M_y − ⌊q·u/16⌋ ≤ c_hi` costs one or two ripple-carry adders and two comparators, with no multiplier.
- The bounds are computed in `long double` with fixed guard terms (relative 10⁻¹³) and a ±4 ULP (or u+2) margin, and only used when at least twice as tight as the interval bound.

Obligation: the guard terms dominate the `long double` evaluation error. Currently argued informally and tested exhaustively on sample boxes (589,824 float inputs across 9 functions, `unit/solvers/refinement/dyadic_refinement.cpp`), not proven.

## 7. Congruence

- **Structural sharing** (`approx_cache`, fork): two approximated operations with the same operator, type, rounding-mode literals and operand literal vectors share one result; operands of commutative operators (`*`, float `+`, float `*`, the multiplicands of `fma`, `hypot`) are sorted first. Sound because each operator is a function of its operand bits and rounding mode, and these operators are commutative in CBMC's semantics, including signed zeros. NaNs are canonical in CBMC, so payload asymmetry on real hardware does not arise.
- **Lazy Ackermannization** (patch, `--no-dyadic-lazy-congruence` disables): in each spurious round, for every pair of approximations of the same operator whose operand *values* (and rounding mode) coincide in the model but whose results differ, add (ops_a = ops_b ∧ rm_a = rm_b) ⇒ res_a = res_b, once per pair. This is Ackermann's reduction [Ack54] applied on demand, as in dynamic Ackermannization in SMT solvers [BCF+06]. Valid for the same reason; for libm functions it relies on the library being a (deterministic) function.

Why it matters for equivalence checking: two implementations compute equal values through different circuits (a switch block versus an `if`, or two calls to the same uninterpreted function), so equal values sit on different literals and structural sharing cannot see them. Proving each downstream floating-point pair equal by bit-blasting is the classic hard miter. Treating operations as uninterpreted with functional consistency is the standard remedy in equivalence checking [BD94] and regression verification [GS09].

## 8. Evidence so far

From the X2C case study (`~/cbmc_examples/test/cbmc/bench/results.md`, 900 s timeout, 4 cores):

- Stock CBMC (distro 6.6, release 6.11.0; MiniSat or CaDiCaL) proves only the obligations without a floating-point multiply/divide miter, with one exception: CaDiCaL proves the three-operation washout in 598 s.
- The fork proves the unit-level miters (math blocks, washout; PI block with CaDiCaL) but no subsystem step proof.
- The fork plus lazy Ackermannization proves all seven step proofs with MiniSat (six with CaDiCaL: the EKF times out), but times out on the math-block unit proof with MiniSat (2 s with CaDiCaL).
- Ablations with CaDiCaL: structural sharing on/linear envelopes off matches the full fork; structural sharing off falls back to stock behaviour.
- Ablations (MiniSat, [../results/x2c-ablation](../../test/cbmc/bench/experiments/results/x2c-ablation/README.md)): with lazy Ackermannization on, making operations exact at the first spurious model (E) fails 5 of the 6 non-trivial step proofs, while point lemmas only (P, no interval information) proves 5 of 6 as fast as or faster than the full method. So for equivalence checking the effective combination is point-lemma refinement plus congruence; the interval bounds matter elsewhere (the math-block unit proof: 13 s with boxes and structural sharing, 645 s with point lemmas; transcendental functions).
- Congruence on upstream `--refine-arithmetic` (prototype, MiniSat, [../results/refine-congruence](../../test/cbmc/bench/experiments/results/refine-congruence/README.md)): 1/10 → 7/10 X2C proofs, 0/6 → 3/6 step proofs, with no interval machinery at all. The washout proof is solved by structural sharing alone (0 lazy lemmas); rudder and lateral by lazy Ackermannization (26 and 106 lemmas). GPS and longitudinal, which P proves, still time out, so some of the fork's other changes to the refinement loop also matter there (not yet isolated). Dropping upstream's initial under-approximation, as the fork does by default, makes upstream + congruence worse (lateral 115 s → timeout; more operations go exact), so it is not that ([../results/refine-no-underapprox](../../test/cbmc/bench/experiments/results/refine-no-underapprox/README.md)); nor is running MiniSat's preprocessor only once (same proofs, slower: [../results/refine-one-shot-simplifier](../../test/cbmc/bench/experiments/results/refine-one-shot-simplifier/README.md)). Conversely, switching the fork's own under-approximation on does not help it (full method: trades math blocks for EKF; points only: 7 → 4 of 8; [../results/fork-underapprox](../../test/cbmc/bench/experiments/results/fork-underapprox/README.md)). The points-only run proves longitudinal with 103 of 114 float operations exact, so on those proofs the fork's edge is cheaper SAT calls rather than keeping operations abstract. Part of what makes those SAT calls cheap is plain sharing: bit-precise Bitwuzla proves math blocks and washout instantly because, after `define-fun` expansion, both sides' operations are the same hash-consed term, whereas CBMC's encoder builds one circuit per side over the same literals; reusing circuits with identical operand literals (`--share-float-ops`) recovers this on math blocks ([../results/smt-solvers/vacuity](../../test/cbmc/bench/experiments/results/smt-solvers/vacuity/README.md), [../results/share-float-ops](../../test/cbmc/bench/experiments/results/share-float-ops/README.md)).

From the ADR (fork's own regression set): transcendental properties stock CBMC cannot prove (its `math.c` models are deliberately coarse), and 2–5× speedups on small double-precision chains; also multi-operation regressions that Phase 5 fixed with heuristics.

## 9. Known weaknesses a reviewer will raise

1. Heuristic constants: split caps (12/16 float add/sub vs mul/div at 32 bits, 24/48 at 64 bits), 3 bits per split, deep/full-depth caps, the slope set, guard magnitudes. Need either justification or sensitivity data.
2. Run-to-run sensitivity: refinement follows whichever spurious model the SAT solver returns, so results swing between solvers (D vs D-cad on the EKF and math-block proofs).
3. Transcendental enclosures depend on host `long double` libm accuracy (§5).
4. Size: ~9k lines including a 2.2k-line new file and a 2.2k-line diff to `refine_arithmetic.cpp`; a new solver mode next to `--refine-arithmetic`.
5. The ±u ULP libm model changes what a counterexample means.
