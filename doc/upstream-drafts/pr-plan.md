# Plan: getting the work upstream

Status: first draft (Claude, 2026-12-17). Decisions marked **(Scott)** are his.

## Strategy

1. **RFC issue first** ([../pr-drafts/00-rfc-issue.md](00-rfc-issue.md)). The fork is ~9k lines and adds a solver mode next to `--refine-arithmetic`. That is a maintenance commitment, so ask the maintainers before sending code. Questions to ask:
   - new mode, or improvements to the existing `--refine-arithmetic` (preferred by us if they agree)?
   - acceptable model for `<math.h>` (±u ULP band, correctly rounded, or uninterpreted)?
   - is host `long double` acceptable for enclosures, or do they want MPFR / a correctly rounded library?
   - CI budget for the unit tests (the dyadic unit test currently runs ~15M assertions).
2. **Then a PR series**, each PR one feature, with tests and data, following `.github/pull_request_template.md` (commit bodies explain why; performance claims carry data points in the commit message; user-visible behaviour documented in `doc/cprover-manual/`; formatting-only changes in separate commits).
3. **Optionally a paper** (workshop or tool paper) on the X2C case study **(Scott)**.

## Proposed PR series

Order: smallest and least controversial first, to build trust; each PR useful on its own.

| # | PR | Scope | Depends on | Evidence needed |
|---|---|---|---|---|
| PR1 | Fixes to `--refine-arithmetic` | **soundness: point lemmas and the exact circuit ignore a non-constant rounding mode** ([results/refine-arith-rounding-bug](../../test/cbmc/bench/experiments/results/refine-arith-rounding-bug/README.md), reproduced in 6.6, 6.11.0, develop); `fma` not overridden in `bv_refinementt`; the disabled (`#if 0`) mantissa under-approximation loop. (MiniSat's simplifier is already kept under refinement upstream.) | – | regression test per fix |
| PR0b | SMT2 back end fixes (independent of the rest) | float members of flattened structs in FP-theory mode (ill-typed `concat`; prototype fix in `~/cbmc-bench/smt2-fpa-struct`, [../results/smt-solvers](../../test/cbmc/bench/experiments/results/smt-solvers/README.md)); 3-argument `concat` in the bit-blasted float encoding (MathSAT rejects it); possibly Bitwuzla model parsing in Boolector mode; `get-value` on uninterpreted function symbols (MathSAT rejects it) | – | regression tests with `--bitwuzla`/`--mathsat`/`--fpa` on a struct with float members |
| PR1b (candidate) | Sharing in the eager encoder | **Scope decided by Scott 2026-12-19: patch v5, without v6's commutative normalisation (that is PR1c).** Reuse the circuit of an operation whose operand literals match one already built: float arithmetic and typecasts (valid constant rounding mode only), integer arithmetic and shifts, integer divide/remainder only with a provably non-zero divisor (patch v5). Recovers the sharing SMT solvers get from hash-consing; on uav_02 it takes CaDiCaL from > 600 s to 17 s. About 130 lines in `boolbv`, no refinement involved; if-then-else and comparisons not yet shared | none | X2C eager runs, same binary: CaDiCaL 6/10 vs 2/10 without (= bit-precise Bitwuzla's 6), MiniSat 2–3/10 (results/share-float-ops); regression differential 87/87 as expected; cache memory negligible where nothing is shared (modes 259 vs 260 MB). FOC (results/foc-hard): first integer products shared, CNF 6–13% smaller, no new proofs. Full CORE suite (results/share-regression-full, 2026-12-18 overnight): 1,007 tests (default `make test` set minus tests that select another solver/mode), identical exit codes with and without the flag (MiniSat and CaDiCaL), all as expected; but sharing fires in only 68 of them and never on float arithmetic, so the float part rests on the UAV runs and unit tests: upstream will want dedicated regression tests. Patch v6 (results/share-commutative, 2026-12-19 overnight) adds commutative operand normalisation (integer + and *, float + and *; soundness argument for the float circuits in that README): `a*b == b*a` TO → 0.1 s, no effect on the three hard FOC proofs, the 20 FOC cone proofs (E5) or the 10 UAV proofs (identical CNFs to v5: no commuted duplicates there), unit controls and 87-test differential clean; the full-suite run (E3) was on v5. To do: a v4 + CaDiCaL run to separate v4 from v5; dedicated regression tests: done 2026-12-19, six tests passing on v5 and v6 ([results/pr1b-regression-tests](../../test/cbmc/bench/experiments/results/pr1b-regression-tests/README.md), [patch](../../test/cbmc/bench/experiments/patches/pr1b-regression-tests.patch)) |
| PR1c (optional, after PR1b) | Commutative normalisation in the sharing cache | patch v6 on top of PR1b: sort the operands of integer `+`/`*` and float `+`/`*` before the cache lookup, so `a*b` and `b*a` share one circuit | PR1b | results/share-commutative: `a*b == b*a` TO → 0.1 s, but no effect on any X2C or FOC benchmark (no commuted duplicates there). Before offering it: an argument for float `*` that reviewers accept (the SAT check of `_Float16` multiplication order timed out, also with CaDiCaL at 900 s and with each fixed rounding mode), the full suite on v6, and a benchmark where it matters. Offer only if PR1b's reviewers ask for it or a case study needs it |
| PR2 | Congruence in refinement | structural sharing of approximations modulo commutativity + lazy Ackermannization; ablation flags | PR1 (or none) | X2C step proofs; UC2/UC7 regressions from the fork; unit tests. Measured: 1/10 → 7/10 with MiniSat (results/refine-congruence) and with CaDiCaL (results/ruc-cadical, 2026-12-18: same 7, math blocks 1 s; GPS/longitudinal/EKF still TO, D-cad 9/10) |
| PR3 | Interval lemmas on an adaptive dyadic partition (binary int/float ops) | `dyadic_interval.*`, box keys, split policy, fallback caps, activation literals, topological order | – | fork regressions; X2C unit proofs; SV-COMP floats; differential testing vs eager |
| PR4 | `<math.h>` lowering + enclosures | `lower_dyadic_math.*`, unary and binary enclosures, `--dyadic-libm-ulp` | PR3, and agreement from the RFC on the libm model | transcendental regressions; soundness tests vs a correctly rounded reference |
| PR5 | Piecewise-linear enclosures | secant/tangent bounds with shift-add slopes | PR4 | `math_expf_linear`, `math_pythagorean_linear` |

**Order decided by the ablation** ([../results/x2c-ablation](../../test/cbmc/bench/experiments/results/x2c-ablation/README.md)): **PR2 (congruence) goes first, ahead of the interval machinery (PR3).**

- With congruence on, point lemmas alone (ablation P) prove 5 of the 6 non-trivial X2C step proofs as fast as the full method; going exact immediately (E) fails 5 of 6; the fork without lazy congruence (B) proves none.
- So PR2 targets the *existing* `--refine-arithmetic` (which already refines floats with point lemmas before going exact). **Measured** ([../results/refine-congruence](../../test/cbmc/bench/experiments/results/refine-congruence/README.md)): a 148-line prototype (`--refine-congruence`) takes upstream `--refine-arithmetic` from 1/10 to 7/10 X2C proofs (step proofs 0/6 → 3/6), matches P where both prove, and beats P on the math-block unit proof (102 s vs 645 s).
- The remaining gap to P (GPS, longitudinal) is not congruence: the fork also changes several `--refine-arithmetic` defaults (under-approximation off, one-shot MiniSat simplifier, trivial constants go to the circuit, a topological propagation pass, a cost-dependent fallback cap). Ablate those next; some may belong in PR1.
- PR3 (interval lemmas) then has to justify itself on different evidence: unit miters (math blocks 13 s vs 645 s), transcendental functions (PR4 depends on it), the fork's double-precision regressions.

## Before anything is public (checklist)

Evidence:
- [x] Ablations E and P (done: congruence + point lemmas carries the step proofs)
- [x] R vs R+congruence on `--refine-arithmetic` (done, [../results/refine-congruence](../../test/cbmc/bench/experiments/results/refine-congruence/README.md): 1/10 → 7/10 X2C proofs, 0/6 → 3/6 step proofs; GPS, longitudinal, EKF still time out)
- [ ] Ablate the other fork defaults on the prototype, one at a time, to place each in PR1, PR2 or its own PR:
  - [x] under-approximation off: worse (7/10 → 6/10), keep upstream's ([../results/refine-no-underapprox](../../test/cbmc/bench/experiments/results/refine-no-underapprox/README.md))
  - [x] one-shot MiniSat simplifier: worse (same 7/10, lateral 115 s → 475 s), keep upstream's ([../results/refine-one-shot-simplifier](../../test/cbmc/bench/experiments/results/refine-one-shot-simplifier/README.md))
  - [ ] trivial-constant bypass
  - [ ] topological propagation pass
  - [ ] fallback cap (5 vs cost-dependent)
- [ ] Upstream regression suite with `--refine-dyadic` on every float/int-arithmetic test (`regression/cbmc/Float*`, `floatbv*`, arithmetic dirs), all verdicts equal to default mode
- [ ] SV-COMP `ReachSafety-Floats` (or a subset): verdicts and times, default vs `--refine-arithmetic` vs `--refine-dyadic`
- [ ] Differential fuzzing vs eager mode on random float/int expressions (no verdict mismatch)
- [ ] Unit-test runtime of `unit "[dyadic]"`
- [ ] Check what `.github/performance/benchcomp-*` runs on PRs, so our numbers line up with theirs

Code and docs:
- [ ] Rebase onto current `develop`
- [ ] Split into the commits above; clang-format; Doxygen on new functions (`CODING_STANDARD.md`)
- [ ] User-guide section in `doc/cprover-manual/`
- [ ] Rewrite the ADR for upstream: standard terms ([method.md](../foundations/method.md)), citations, no local paths (`/home/scott/...`), no implementer/orchestrator instructions, no companion-repo references
- [ ] Verify every reference in [references.md](../foundations/references.md)

People:
- [ ] **(Scott)** Review the lazy-congruence patch (written by Claude) and decide authorship / co-author trailers
- [ ] **(Scott)** Approve the RFC text and post it himself (or tell us to)

## Risks

- Maintainers may prefer no new mode; be ready to fold into `--refine-arithmetic`.
- Heuristic constants invite "why 12?" questions; sensitivity data helps.
- Upstream activity in `float_bv`/`float_utils` and `math.c` (the fork already avoids editing them).
- Results swing with the SAT solver's trajectory; report multiple solvers or repeated runs rather than single best times.
