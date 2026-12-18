# hand-code/foc

Hand-written ISO C99 / MISRA C:2012 / BARR-C:2018 implementation of the PMSM field-oriented controller in `../../model/foc/foc_ctrl_io.h`. It is a drop-in replacement for the X2C-generated FiP32 controller in `../../mbd/foc/generated`, formatted with `clang-format --style=Microsoft`, and meant to match it exactly: every output bit is identical at every step, for every input sequence that meets the interface contract (`doc/foc/controller_interface.md` section 6: finite float inputs with |x * scale| < 2^63).

## Design

The code is organised the way a motor-control engineer draws the loop: transforms, speed estimate, PI controllers, voltage limiting, modulation, protection. No block diagram, no pointers between blocks. About 1330 lines in total (of which about 70 are the two table arrays) replace the 1319-line generated `X2C.c` plus the 40-odd library block sources it calls.

| Module | Contents |
|---|---|
| [q31.h](q31.h) / [q31.c](q31.c) | Q31 arithmetic: saturating add/sub/neg (never INT32_MIN), multiply (floors, with the INT32_MIN fix-up), constant-gain multiply with a binary-point shift, divide (saturates at \|num\| >= \|den\|, 0/0 = 0), sin/cos and square-root table interpolation (tables copied verbatim), wrapping angle and phase arithmetic, float to Q31 input conversion. The only arithmetic right shift is in one function. |
| [foc_transforms.c](foc_transforms.c) | Clarke, one sin/cos evaluation, Park, inverse Park. |
| [foc_pi.c](foc_pi.c) | One PI type: config struct (Kp as mantissa + shift, Ki Ts in Q31), output limits, conditional-integration anti-windup, enable behaviour. Used for the speed loop and both current loops. |
| [foc_speed.c](foc_speed.c) | Start-up generator (speed-reference ramp, open-loop angle) and the encoder speed estimate (angle difference, gain, first-order low-pass). |
| [foc_modulation.c](foc_modulation.c) | Voltage circle radius, circle limitation, DC-bus compensation, inverse Clarke, min-max zero-sequence injection, duties. |
| [foc_protection.c](foc_protection.c) | Over-current test and the latch that holds until enable falls. |
| [foc_ctrl.c](foc_ctrl.c) | `foc_ctrl_init/step`, float to per-unit input conversion, the sample sequence, outputs. All state is in one `static foc_ctrl_t s_ctrl`. |
| [foc_tuning.h](foc_tuning.h) | Every constant, named, with the real-valued design value in a comment next to the integer the controller is defined by. |
| [foc_types.h](foc_types.h) | `foc_ab_t`, `foc_dq_t`, `foc_abc_t`, `foc_sincos_t`. |

Per sample: convert and clamp the inputs; run the start-up generator (it sees the previous sample's latch); Clarke, Park with one sin/cos; speed estimate; over-current latch from this sample's (id, iq); speed PI, then d/q PIs with decoupling feed-forward; circle limit; DC-bus compensation; inverse Park, inverse Clarke, min-max injection, duties.

### Deliberate restructurings (each exact, proven by the miter and exercised by the fuzzer)

- **Input clamp merged with the conversion saturation.** The generated code clamps `(int64)(x * scale)` to +-INT32_MAX and then to the design range; the range is inside +-INT32_MAX, so one clamp gives the same value (`q31_from_float`).
- **PI enable edge replaced by integrator clearing.** The generated PI keeps its integral while disabled and reloads it from `INIT` (always 0 here) on the rising edge of enable, which needs an `enable_old` flag. Here the integral is cleared whenever the PI is disabled, so the first enabled sample starts from zero without any flag. Observable behaviour is identical.
- **One `running` flag for the ramp and the open-loop angle** (the generated model has two `enable_old` copies of the same signal).
- **Operand order**: sums and products are commuted in places (`beta = sin d + q cos`, `iq` feed-forward product `w id` vs `id w`, `v + offset` vs `offset + v`, `vq` limit product). Add/Mult/Max/Min are commutative, so this is exact.
- **Gain -0.5 as a shift**: `(a * -2^30) >> 31` is `floor(-a / 2)`, written `-((a + 1) >> 1)` (`q31_neg_half`).
- **Duty sum and saturation merged**: `1/2 + k m` is formed in 64 bits and clamped to [0, 0.999999] once; the intermediate +-INT32_MAX clamp of the sum can never matter because the final range is inside it.
- **Over-current compare**: the `AutoSwitch` / `Bool2Q31` / `Q312Bool` chain is `|i| >= 0.6`.
- **PT1 without the `u(k)` term** (its coefficient is 0 for the zero-order-hold design), **PI integral step without the `31 - sfrb0` shift** (all Ki Ts are Q31, so it is 0), **`Sub(0, id)` as negation**, **L2Norm sum in `uint64_t`** (differs from the generated code only when both inputs are INT32_MIN, which no signal reaches: all sources are saturated to +-INT32_MAX).
- **`Mult` INT32_MIN fix-up applied locally**, not by writing back into the source signal. `Sin` / `Cos` can return INT32_MIN for some angles (foc_02c), so the fix-up is live for the Park and inverse Park products; the generated `Mult` applies the same fix-up to its input (every reader of a sine or cosine signal is a `Mult`), so the products are equal. Every other multiplier input is saturated. It also keeps `q31_mul` total for any int32.

What is **not** restructured, because the rounding is part of the behaviour: every `(a * b) >> 31` stays where it is, `Div` truncates toward zero, the speed-estimate low-pass floors its two products separately, and the Q62 integrators and the angle accumulator keep their bit layout.

### Corner cases kept on purpose

- `q31_div`: saturates to +-INT32_MAX when |num| >= |den| (with den = 0 counted as positive) and 0/0 = 0. The voltage-circle limit relies on it: `radius / |v|` saturates to "1.0" exactly when |v| <= radius.
- Add/sub/gain/negation clamp to +-INT32_MAX, never INT32_MIN; `Real2Int`-style conversion clamps to the design range.
- While the start-up generator is inactive the ramp passes `w_ref` through unlimited (it feeds the speed-PI error, whose PI is also off) and the angle output is 0; on becoming active the ramp restarts at the current sample's estimated speed `w_est` (flying restart; the estimate is computed first in the sample and keeps tracking while disabled) and the angle at `theta_enc`. It is gated by the *previous* sample's latch, so it restarts one sample after a fault.
- The first sample after init counts the encoder difference as 0 (`primed`).
- The latch is `enable && (over || latched)`; `fault` is visible in the step where it is set, and the PIs and duties are disabled in that same step (`active = enable && !fault`).
- Duty upper limit 0.999999 so a float duty is strictly below 1. Any non-zero `enable` / `closed_loop` byte is true.
- PI anti-windup holds the integrator only when the output is limited and the error pushes further into the limit.

### Undefined behaviour avoided

The generated code is only reproducible with GCC at -O2 because it relies on UB; the hand code does not.

| X2C does | Hand code |
|---|---|
| `(int64)num << 31` in `Div`, `INIT << 31`, `(b0 * in) << (31 - sfr)` with negative values (left shift of a negative value) | Multiplication by a constant (`num * 2^31` in `int64_t`), no left shifts of signed values anywhere. |
| `uSub` / `uI` accumulator / `HALFPI - IN` overflow `int32` / `int64` | Wrapping arithmetic in `uint32_t` / `uint64_t`; the open-loop phase is a `uint64_t`, the PI integral wraps the same way (`q31_acc_add`). |
| Implicit `int64 -> int32` narrowing of out-of-range values (uI output) | Reinterpretation of the low 32 bits written without an out-of-range conversion (`angle_from_bits`, `q31_acc_add` use subtraction of 2^31 / 2^63, no implementation-defined conversion). |
| `sum of two squares` in `int64` can reach 2^63 | Done in `uint64_t`. |
| `Mult` writes back into its input | Local fix-up. |
| `(int64)(float)` of NaN, Inf or out-of-range floats | Same conversion; **excluded by the interface contract** (finite, |x * scale| < 2^63). Nothing is added beyond X2C's behaviour there. |

One platform assumption remains, documented in `q31.h` and confined to `q31_shift_right`: right shifts of negative `int64_t` are arithmetic (GCC, Clang and CBMC all do this; implementation-defined, not undefined, in C99). MISRA rule 10.1 is suppressed for that one line inline.

## State and its correspondence to the X2C model

`foc_ctrl_t s_ctrl` holds exactly these registers (all other block outputs are recomputed every sample).

| Hand field | Type | X2C state it corresponds to (`x2cModel.blocks...`) |
|---|---|---|
| `startup.ramp` | `q31_t` | `sangle.bw_ref_rl.Out` (rate limiter output; also its pass-through value while inactive; loaded from `Init` = `w_est` on the rising edge) |
| `startup.phase` | `uint64_t` (Q62) | `sangle.btheta_ol.i_old` (`int64`, same bits) |
| `startup.running` | `bool` | `sangle.bw_ref_rl.enable_old` = `sangle.btheta_ol.enable_old` (always equal) |
| `speed.theta_prev` | `q31_t` | `sspeed.btheta_z.In_old` |
| `speed.primed` | `bool` | `sspeed.bstarted.In_old` (`Delay_Bool` fed by constant true) |
| `speed.raw_prev` | `q31_t` | `sspeed.bw_est.in_old` (PT1 input memory) |
| `speed.speed` | `q31_t` | `sspeed.bw_est.Out` (PT1 output) |
| `speed_pi.integral` | `int64_t` (Q62) | `scurr.sw.bpi.i_old` if `scurr.sw.bpi.enable_old`, else 0 |
| `d_pi.integral` | `int64_t` (Q62) | `scurr.bpi_d.i_old` if `enable_old`, else 0 |
| `q_pi.integral` | `int64_t` (Q62) | `scurr.bpi_q.i_old` if `enable_old`, else 0 |
| `protection.latched` | `bool` | `sprot.bfault_prev.Out` (`LoopBreaker_Bool`) |

Every other generated-model state (the three PIs' `enable_old`, which equals the previous `active`; `Delay`/`AutoSwitch` status pointers; block outputs) is either redundant with the above or recomputed in the same sample. The PI integrals are the only couplings that are conditional: the generated PI keeps a stale `i_old` while disabled, which is never read because the rising edge reloads it.

## Verification

| Check | Command | Result |
|---|---|---|
| Quality gates (blinky's flags) | `make check` here | format, gcc `-fanalyzer`, clang, clang-tidy (CERT, bugprone, analyzer, misc), cppcheck MISRA C:2012 all pass |
| Closed-loop simulation, all 7 scenarios, hand controller alone | `cd ../../model/foc && make lib IMPL=hand && python3 sim.py all --ctrl hand` | 7/7 PASS |
| Same scenarios, lockstep against the X2C library | `python3 sim.py all --compare mbd,hand --tol 0` | max difference 0 on every output, every step, all 7 scenarios |
| Differential fuzzing (IEEE edge cases, table-segment angles, trip-level currents, enable / mode toggles, PI wind-up) | `make -C ../../test/foc_diff run STEPS=1000000` (also `make -C ../../test foc-diff`) | 1 000 000 steps, no mismatch; also 2 000 000 (seed 1) and 1 000 000 (seed 7) |
| Hand code built with UBSan (`-fsanitize=undefined,float-cast-overflow`, no recover) against the generated library | fuzzer, 1 000 000 steps | no report, no mismatch |
| CBMC equivalence proofs (induction over all states and inputs): base case, unit proofs, cone proofs `foc_10a..g`, `foc_11a/b`, `foc_12a..c`, `foc_13`, `foc_14`, `foc_15a..c`, glue `foc_20a`, structural check `foc_wired_closure.py`; assembled in `test/cbmc/bench/foc_results_minisat.md` | PASS for every proof of the chain with stock cbmc 6.11 and MiniSat in 2 GB (the monolithic `foc_10_step_modes`, `foc_10b`, `foc_11` and the unit combination `foc_02_q31_blocks` are kept as solver benchmarks and do not finish) |
| CBMC undefined-behaviour proof, hand code alone, all checks on | `test/cbmc/proofs/foc_30a..j` (the monolithic `foc_30_hand_ub_strict` times out and is kept as a benchmark) | PASS (every function for every argument; the glue with stubbed callees) |

### Does the fuzzer notice mistakes? (hand-applied mutants, reverted)

| Mutant | Fuzzer (1M steps, seed 1) | Closed-loop lockstep sim |
|---|---|---|
| `q31_mul` truncates toward zero (`/ 2^31`) instead of flooring | caught at step 1 | caught |
| `q31_neg_half` as `-(a >> 1)` (drops the `+ 1` rounding) | caught at step 10 | caught |
| start-up ramp restarts from `w_ref` instead of `w_est` | caught at step 0 | not run |
| start-up ramp restarts from 0 instead of `w_est` (the old behaviour) | caught (1M steps, first mismatch at a re-enable on a spinning rotor) | caught (differs bit-wise) |
| `q31_div` saturation `>=` -> `>` | caught at step 564 159 | missed |
| PI anti-windup hold dropped | caught at step 5 040 | missed |
| latch without the `enable` term | caught at step 362 | caught |
| `0x80000000` fix-up removed from `q31_mul` | missed (dead code: no reachable INT32_MIN multiplier input) | missed |
| over-current compare `>=` -> `>` | missed (needs `|i|` exactly 0.6 pu) | missed |
| PI hold `err > 0` -> `err >= 0` | missed (equivalent: with `err = 0` the integral step is 0) | missed |

The last three were left to the proofs. Result (`test/cbmc/bench/foc_mutant_proof.sh`): the `>=` -> `>` over-current mutant is caught by `foc_10c_step_fault` (a genuine difference at one point of the (id, iq) plane); the `0x80000000` fix-up mutant is caught by `foc_10f_step_park` (the fix-up is not dead: `Sin`/`Cos` can return INT32_MIN, see `foc_02c`; the fuzzer simply never drew such an angle against a non-trivial operand); the `err >= 0` hold mutant is an equivalent mutant and no proof can or should catch it. All eight mutants in the proof-side list of `test/cbmc/bench/foc_results_minisat.md` are caught.

## Files
- `foc_*.h` / `foc_*.c`, `q31.h` / `q31.c`: the controller (see the table above).
- [Makefile](Makefile): the same gates and flags as `hand-code/blinky` and `hand-code/uav` (`make check`); `--inline-suppr` is added for the one rule 10.1 suppression, and rule 2.5 is suppressed for the *generated* `foc_ctrl_io.h` only (`FOC_CTRL_TS` is a published constant).

The controller library used by the simulator is built from this directory by `model/foc/Makefile` (`make lib IMPL=hand`, producing `build/libfoc_ctrl_hand.so` next to `libfoc_ctrl_mbd.so`).
