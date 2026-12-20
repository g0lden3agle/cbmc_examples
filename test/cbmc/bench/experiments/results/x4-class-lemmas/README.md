# X4: IEEE class lemmas up front (`--dyadic-class-lemmas`)

**Question** (plan X4; survey H17, CS6). The EKF dropped-term mutant (`uav_13_step_ekf`) differs from the model only on signed zeros and infinities, and D gave no verdict in 1200 s. Does it help to state, before any interval refinement, the exact IEEE class and sign rules of every abstracted float operation: NaN propagation, ∞ and 0 absorption, the sign XOR, signed-zero sums and the overflow direction? The goal is that the solver reaches the special-value region at once.

**Branch / commit.** `~/cbmc-exp`, `exp/basis-04-class-lemmas` 05d12c1e15, stacked on X1b 763a09cbf3. New `src/solvers/refinement/float_class_lemmas.{h,cpp}` (279 lines) and a hook in `add_approximation` (dyadic branch, +36). It uses only `float_utilst`'s public class predicates; `float_utils`/`float_bv` are untouched. Every rule is guarded by `valid(rm)`. Telemetry: `Dyadic class lemmas: ops N, clauses C`, printed only with the flag. Benchmarked with the snapshot `~/cbmc-bench/exp-bins/x2/cbmc` (f143e0f1de = X4 + X2; X2's flags off).

**Soundness checks (subagent; snapshot = the binary it tested).**
- **Unit test `[float_class_lemmas]`** (6,166 assertions):
  - for every lemma, its negation is **UNSAT against the exact `float_utilst` circuit**, for all binary16 *and* binary32 operands with a fully symbolic rounding mode, for `+ − × ÷`;
  - 13 binary16 class representatives × 13 × 5 modes are SAT with the `ieee_floatt` result.
- **Regression suites.** `regression/cbmc/dyadic_refinement` passes 36/36 with and without the flag. All 56 `*[Ff]loat*` dirs of `regression/cbmc` give identical verdicts with and without the flag.
- **Flag-off invariance** vs x1b on 5 tests: identical full output. On the snapshot: XD = x0 on uav_04 and uav_10 ([../x2-shiftnorm/invariance.md](../x2-shiftnorm/invariance.md)).
- **Agent finding.** With an *invalid* rounding mode, `float_utilst` is not exact even on exact results (`0 + 0x2400 → 0x2401`), hence the `valid(rm)` guard.
- **Pre-existing fork issue found on the way.** `Float-div-subnormal` FAILS under `--refine-dyadic` with or without this flag, also on Scott's fork build. See the log.

**Commands.** [../../../theory/x4x2_queue.sh](../../../theory/x4x2_queue.sh), output [../x2-shiftnorm-x4-run.out](../x2-shiftnorm-x4-run.out), 2026-12-20 14:51–15:06. EKF mutant: `timeout 900 ./mutant_proof.sh uav_13_step_ekf uav_attitude_ekf.c 'const float pred = m->h + (m->c_theta * (b->theta - lin->theta));' 'const float pred = m->h;' <x2 cbmc> --refine-dyadic --dyadic-class-lemmas` ([mutation.diff](mutation.diff), [ekf_mutant.out](ekf_mutant.out), [ekf_mutant.cbmc.log.gz](ekf_mutant.cbmc.log.gz)).

## Micro-tests (120 s; [micro/results.md](micro/results.md); cells: verdict, time, first CNF vars/clauses)

| test | expect | XD | XD-class | Bzb |
|---|---|---|---|---|
| signed_zero_mutant (`x + y*0.0f` vs `x`, bitwise) | ✗ | ✗ 0.1 s | ✗ 0.1 s | ✗* |
| inf_mutant (`x - x` vs `0.0f`) | ✗ | ✗ 0.2 s | ✗ 0.1 s | ✗* |
| nan_rule (`isnan(a*b)` ↔ NaN rule) | ✓ | ✓ 0.2 s | ✓ 0.1 s | ✓ 0.1 s |

\* Bzb `ERROR` is the expected `sat` (counterexample) that CBMC cannot parse in Boolector mode. Internally the lemmas do what they should; they are just too small to show at this scale (subagent, 3 runs each).
- `nan_rule` is proved by the lemmas alone: 1 iteration and 0 cells, against 66 iterations, 64 cells and a circuit fallback without them.
- The mutants are found in 2 iterations instead of 7–12.

## UAV (300 s)

| run | XD (D) | XD-class | telemetry |
|---|---|---|---|
| uav_04_washout_block | ✓ 0 s | ✓ 0 s | 5 ops, 3,099 class clauses |
| uav_10_step_modes | ✓ 58 s | ✓ 72 s (< 2×, noise) | 42 ops, 32,228 class clauses |
| uav_02_math_blocks | TO (as archived D) | TO | |
| **uav_13_step_ekf, dropped-term mutant** | no verdict in 1200 s (archive, `bench/README.md`) | **no verdict in 900 s** (timeout, rc 124) | 1,104 spurious-witness refinements, 227 exact-circuit fallbacks, then killed |

## Gate: **fail.**
Success needed the EKF mutant to FAIL within 900 s. It did not. The class lemmas are sound, they cost under 2× on smoke, and they make class-level micro questions trivial. But the EKF counterexample needs a *specific* signed-zero/∞ assignment propagated through the whole EKF update (a −0 accelerometer reading against a −0 prediction, or an infinite `c_theta`). Right up to the timeout, the log shows the run still refining `floatbv_mult`/`floatbv_minus` interval cells (dyadic depth 3, 5–10 splits) and falling back to exact circuits (227 times). Stating the class rules did not keep the solver out of the finite-value refinement.

## For the survey
H17 tested in its cheap form, the class rules added as lemmas next to the interval abstraction: **negative for the motivating mutant**. A class-level *miter* as a separate first stage remains untested. That means abstracting every float to its class, proving or refuting class equivalence with only the class tables, and only then refining finite values. The run suggests that this separation, not the extra lemmas, is what H17 needs. With both stages in one SAT problem, the solver is free to work on the finite region first.
