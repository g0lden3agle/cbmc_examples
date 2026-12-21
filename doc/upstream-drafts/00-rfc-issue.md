<!--
Draft RFC issue for diffblue/cbmc. Status: first draft (Claude, 2026-12-17).
Not to be posted without Scott's approval. Every number must trace to ../results/.
Numbers marked TODO are pending.
-->

# RFC: interval and congruence lemmas for `--refine-arithmetic` (floating-point equivalence checking)

## Problem

Proving that two C implementations of the same floating-point computation agree bit-for-bit (e.g. legacy model-generated code versus a hand-written rewrite) produces miters on IEEE-754 multiplication and division. With eager bit-blasting these are out of reach beyond a handful of operations: in our case study, CBMC 6.11.0 times out after 900 s on every proof that contains such a miter, with one exception (CaDiCaL proves a three-operation filter in 598 s). `--refine-arithmetic` [Brillout, Kroening, Wahl 2009] does not help there either: after a few point lemmas it falls back to the full circuit.

## What I built

A refinement mode on top of `bv_refinementt` (fork: TODO link, branch `feat/dyadic-mra-refinement`), with these parts:

1. **Interval lemmas on an adaptive partition aligned with the encoding.** A box is fixed by the operands' sign, exponent and top fraction bits (top bits for integers), so its guard is a conjunction of existing literals. The lemma is "operands in box ⇒ lo ≤ result ≤ hi", with bounds from corner evaluation under directed rounding. Boxes are split only where spurious models land; operations fall back to the exact circuit after a cap.
2. **Congruence.** Structural sharing of approximations with identical operand literals (modulo commutativity), plus lazy Ackermannization: when a model gives two copies of an operation equal operands but different results, add the functional-consistency lemma for that pair.
3. **`<math.h>`.** Body-less calls are lowered to uninterpreted functions with interval and piecewise-linear (secant/tangent) enclosures, under a stated library model (results within ±u ULPs, `sqrt` exact).

Soundness rests on each lemma being valid for the exact semantics and on model checking of SAT answers (standard CEGAR). Description in standard terms, with references: TODO (method.md, rewritten for upstream).

## Evidence

Case study: an X2C-generated Float32 UAV flight controller (about 400 block updates per step) versus hand code, proved equivalent step by step (k-induction style, compositional cuts). 900 s timeout, MiniSat unless stated.

Each cell: MiniSat / CaDiCaL.

| Obligation | CBMC 6.11.0 | fork: interval lemmas + structural sharing | fork + lazy Ackermannization |
|---|---|---|---|
| math blocks | timeout / timeout | 13 s / 27 s | timeout / 2 s |
| PI block | timeout / timeout | timeout / 316 s | 1 s / 1 s |
| washout filter (3 ops) | timeout / 598 s | 0 s / 0 s | 0 s / 0 s |
| subsystem step proofs (filters, rudder, EKF, GPS, lateral, longitudinal) | 0 of 6 / 0 of 6 | 0 of 6 / 0 of 6 | 6 of 6, 1.3–3.6 min / 5 of 6 (EKF times out) |
| ablation: lazy Ackermannization, exact circuit at the first spurious model (MiniSat) | | | rudder 69 s, PI block 485 s; the other 5 step proofs time out |
| ablation: lazy Ackermannization, point lemmas only, no interval bounds (MiniSat) | | | 5 of 6 step proofs, 66–143 s (EKF times out); PI block 0 s; math blocks 645 s |

The ablations suggest that for equivalence checking the decisive part is congruence on top of point-lemma refinement, which is close to what `--refine-arithmetic` already does. I checked this by adding only congruence (structural sharing + lazy Ackermannization, about 150 lines, opt-in flag) to `--refine-arithmetic` on `develop` (MiniSat, 900 s):

| Obligation | `--refine-arithmetic` | + congruence prototype |
|---|---|---|
| math blocks | timeout | 102 s |
| PI block | timeout | 1 s |
| washout filter | timeout | 0 s |
| subsystem step proofs (filters, rudder, EKF, GPS, lateral, longitudinal) | 0 of 6 | 3 of 6 (filters 64 s, rudder 64 s, lateral 115 s) |

This is why I would start with congruence (question 4). The remaining step proofs need more than congruence; I am still measuring which other parts of the fork they depend on.

Fork regression set: TODO summary (transcendental properties the current `math.c` models cannot prove; double-precision chains 2–5× faster). Upstream regression suite and SV-COMP floats with the new mode: TODO.

## Questions for maintainers

1. Would you prefer this as improvements to `--refine-arithmetic` (our preference) or as a separate option?
2. For `<math.h>`: is a ±u ULP library model acceptable, or would you rather keep uninterpreted functions / require correct rounding?
3. Enclosures for transcendental functions are computed with host `long double` plus outward padding. Acceptable, or should this use MPFR?
4. If you are open to it, I would send small PRs in this order: fixes to `--refine-arithmetic` (missing `fma` override, disabled under-approximation loop), then congruence, then interval lemmas, then `<math.h>`. Does that order work for review?
