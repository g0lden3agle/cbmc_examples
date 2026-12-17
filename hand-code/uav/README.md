# hand-code/uav

Hand-written ISO C99 / MISRA C:2012 / BARR-C:2018 implementation of the UAV flight controller in `../../model/uav/uav_ctrl_io.h`. It is a drop-in replacement for the X2C-generated controller in `../../mbd/uav/generated`, formatted with `clang-format --style=Microsoft`, and meant to match it exactly: every output is bit-identical at every step, for every input sequence. NaN outputs only have to be NaN on both sides; payloads are not compared (`doc/uav/controller_interface.md` §6).

## Design

The code is organised the way the book (Beard & McLain, *Small Unmanned Aircraft*) presents the controller: no block diagram, no pointers between blocks. About 1300 lines replace the 4778-line generated model.

| Module | Book | Contents |
|---|---|---|
| [uav_estimator.c](uav_estimator.c) | Ch 8.3–8.5 | Low-pass filters on gyros, pressures and ground speed; altitude and airspeed from pressure. |
| [uav_attitude_ekf.c](uav_attitude_ekf.c) | §8.9.1, Alg. 4 | Two-state roll/pitch EKF. Euler propagation, then sequential scalar accelerometer updates, each gated by χ²(1) < 3.84. |
| [uav_gps_smoother.c](uav_gps_smoother.c) | §8.10 (simplified) | Coordinated-turn propagation between 1 Hz fixes, with a fixed-gain pull toward each new fix. |
| [uav_guidance.c](uav_guidance.c) | Ch 10, Alg. 5/6 | Straight-line and orbit following, orbit roll feedforward, or direct course/altitude commands. |
| [uav_autopilot.c](uav_autopilot.c) | Ch 6 | Course → roll → aileron, yaw-damper washout, successive-loop-closure or TECS longitudinal control, pitch → elevator. |
| [uav_ctrl.c](uav_ctrl.c) | — | `uav_ctrl_init/step`: mode latches, estimator → guidance → autopilot, I/O mapping. All state is in one `static uav_ctrl_t s_ctrl`. |
| [uav_math.c](uav_math.c) | — | Angle wrapping, safe division, `sqrt(|x|)`, saturation, NaN-holding mode latch. |
| [uav_tuning.h](uav_tuning.h) | — | Every gain and limit, named for what it means. |

Arithmetic follows the original order and grouping exactly: IEEE-754 float addition is not associative, so `a*b*c` and `a*(b*c)` round differently, and the model's grouping is part of its behaviour. Within that, the code reads like an ordinary implementation. Structures replace signal wiring. `if`/`else` replaces switch blocks. PI controllers and filters are functions with a configuration struct. All four longitudinal PI integrators run every step, so a mode switch is bumpless.

A few behaviours are kept on purpose because they are part of the model's input/output behaviour:
- **x/0 gives ±FLT_MAX or 0** (`uav_safe_div`), not ±Inf/NaN.
- **`sqrt` takes `|x|`** (`uav_sqrt_abs`). `|−0|` stays −0: `uav_abs` is `x < 0 ? −x : x`, not `fabsf`.
- **Mode inputs latch.** A NaN mode command, or a NaN EKF gate test, keeps the previous selection (`uav_latch_select`). The gate results and the GPS new-fix detection are latched the same way.
- **Angle wrapping** is `fmodf` into [−π, π) plus one ±2π correction, with π rounded to float (`0x40490FDB`).

## Verification

| Check | Command | Result |
|---|---|---|
| Quality gates (blinky's flags) | `make check` here | format, gcc `-fanalyzer`, clang, clang-tidy, cppcheck MISRA C:2012 all pass |
| Closed-loop simulation, all 12 scenarios, lockstep against the X2C library | `cd ../../model/uav && make lib IMPL=hand && python3 sim.py all --compare mbd,hand --tol 0` | max difference 0 on every output, every step |
| Differential fuzzing with IEEE edge cases (±0, ±Inf, NaN payloads, subnormals, FLT_MAX, mode flags around 0.5) | `make -C ../../test/uav_diff run STEPS=1000000` | 1 000 000 steps, no mismatch |
| CBMC equivalence proofs (induction over all states and inputs) | `cd ../../test && make check PROOF=uav_13_step_ekf` (one), `make uav` (all); see [../../test/cbmc/README.md](../../test/cbmc/README.md) | the whole chain (base case + seven induction-step proofs) passes with the dyadic fork plus the lazy-congruence patch, 1.3–3.6 min per proof. Stock CBMC can't finish them ([../../test/cbmc/bench/results.md](../../test/cbmc/bench/results.md)) |
| CBMC undefined-behaviour proof, hand code alone, all checks on | `make check PROOF=uav_30_hand_ub_strict` | passes on every CBMC tested (4 s) |

The fuzzer catches small mutations of the subtle semantics, such as `fabsf` in place of `uav_abs` or dropping the NaN hold. It does not catch dropping the `c_theta * (theta - theta_lin)` term from the x-axis EKF update. The x axis is updated first, while the belief still equals the linearisation point, so that term is `c_theta * (theta - theta)`: a zero, or NaN when `theta` or `c_theta` is infinite. Dropping it changes a result only in corner cases like the sign of a zero (a −0 accelerometer reading against a −0 prediction gives a residual of +0 instead of −0) or an infinite `c_theta`. Testing doesn't reach corner cases like that; the passing CBMC step proofs cover every input, signed zeros included.

The proofs are not vacuous. Three checks against deliberately broken copies of this code, run with the patched fork (`test/cbmc/bench/mutant_proof.sh`):
- `>` in place of `>=` in `uav_latch_select`: `uav_10_step_modes` fails in 130 s.
- `y = y + (B1*r - A0*y_old)` in place of the two separate steps in the washout. This is the kind of harmless-looking regrouping a refactor introduces. `uav_12_step_rudder` fails in 141 s with a counterexample (r = 1.517231e-20) in which the rudder command differs from X2C's in the last bit (`0x2290238A` against `0x22902389`).
- `safe_div(tan_phi * g, vg)` in place of `safe_div(tan_phi, vg) * g` in the GPS course prediction: `uav_14_step_gps` fails in 263 s. This proof uses a compositional cut (test/cbmc/README.md), so this also shows the cut proofs can still fail.

Not every mutant gets a verdict in reasonable time: on the EKF x-term mutant above, `uav_13_step_ekf` was still refining after 20 minutes.

## Files
- `uav_*.h` / `uav_*.c`: the controller (see the table above).
- [Makefile](Makefile): the same gates and flags as `hand-code/blinky` (`make check`). The public interface header is read from `../../model/uav`.

The controller library used by the simulator is built from this directory by `model/uav/Makefile` (`make lib IMPL=hand`).
