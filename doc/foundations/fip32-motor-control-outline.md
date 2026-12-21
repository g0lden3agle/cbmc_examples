# Case study 3: FiP32 motor-control loop (outline for implementation)

Status: outline (Claude, 2026-12-17), requested by Scott. **To be implemented later by another agent session**, then benchmarked and added to the data (§8). Not started.

Read first (when this outline was written in the shared upstreaming folder): that folder's README (ground rules, "Running now" table) and its working log, and in this repository: `mbd/uav/README.md` (how a model is generated from a script), `hand-code/uav/README.md` (hand-code conventions and verification), `test/cbmc/README.md` (proof structure). The UAV case study is the template for everything below; copy its structure rather than inventing a new one.

## 1. Why this model

- **Second hard benchmark family for the paper.** The UAV controller is Float32; blinky is FiP16 and small (expected to be easy, a control family). A paper needs at least one more family where stock CBMC struggles, and Scott wants one that is **not floating point**.
- **Same industrial scenario:** legacy X2C model-generated code, replaced by hand code that looks like it was written by a motor-control engineer, proved bit-exactly equivalent at every step for every input.
- **Hard for the right reasons.** X2C's FiP32 (Q31) blocks are built from operations that are expensive to bit-blast and hard to compare when the two sides are structured differently:

  | Operation | Where (X2C Free 6.6, `~/Documents/X2C/Library/*/Controller/src/*_FiP32.c`) |
  |---|---|
  | 32×32 → 64-bit multiply, then `>> 31` or `>> sfr` | `Mult`, `Gain`, `P`, `PI`, `PILimit`, `PT1`, `TF1`/`TF2`, `Biquad` family, `L2Norm` |
  | 64/32-bit division, `((int64)num << 31) / den`, with saturation when \|num\| ≥ \|den\| | `Div` |
  | 257-entry table, index = top 8 bits, linear interpolation with a 32×24-bit multiply (`lookupTableInt32` in `Controller/Common/CommonFcts.h`) | `Sin`, `Cos`, `Sqrt`, `Exp`, `Asin`, `Acos`, `L2Norm` |
  | float32 → Q31 with clamping: `(int64)((float32)(IN * SCALE))`, clamp to ±INT32_MAX | `Real2Int_Float32_FiP32` |
  | Q31 → float32 | `Int2Real_FiP32_Float32` |
  | `0x80000000 → 0x80000001` input fix-ups, saturating adds in 64 bits | `Mult`, `Atan2`, `Add`/`Sum`/`Sub` |

- **It exercises other code paths than UAV.** Upstream `--refine-arithmetic` sends integer multiply/divide to the exact circuit on the first spurious model (no point lemmas), so congruence should matter even more; the fork has integer boxes; Bitwuzla's abstraction module targets exactly bit-vector multiply/divide (NPZ24 in [references.md](references.md)). The float↔fixed conversions at the boundary are typecasts, which no refinement mode abstracts: a likely weak spot worth showing.

Non-goals: a production-quality drive, or X2C's motor-control library (not in the free tier). Clarke/Park etc. are built from basic blocks, which is fine and adds blocks.

## 2. Controller

Field-oriented control (FOC) of a PMSM, single rate, sample time 50 µs (20 kHz PWM; blinky uses 100 µs). Target size 80–150 blocks, so step proofs are hard but not hopeless. All signals Q31 per-unit inside; float32 only at the inputs/outputs that a driver layer would hand over in engineering units.

Signal flow (each item names the X2C blocks to use):

1. **Inputs and scaling.** Phase currents `ia`, `ib` [A], DC-bus voltage `vdc` [V] and speed command `w_ref` [rad/s] arrive as float32 → `Real2Int_Float32_FiP32` (per-unit scaling) → `Saturation`. Electrical angle `theta_enc` arrives as a Q31 angle from an encoder (full scale ±1.0 = ±π; confirm against X2C's `Sin` documentation). `enable` and `closed_loop` arrive as Bool.
2. **Clarke.** `i_alpha = ia`, `i_beta = (ia + 2·ib)/√3`: `Gain` (1/√3 and 2/√3, Q31 with `sfr`), `Add`.
3. **Park.** `id = i_alpha·cos θ + i_beta·sin θ`, `iq = −i_alpha·sin θ + i_beta·cos θ`: `Sin`, `Cos`, 4× `Mult`, `Add`, `Sub`.
4. **Angle source.** `AutoSwitch`/`ManualSwitch` between the encoder angle (closed loop) and an open-loop start-up angle integrated from a `RateLimiter`ed speed command. Use X2C's **wrapping** blocks for the angle: `uI` (unlimited integrator: Q62 `int64` accumulator, output `(int32)(I_OLD >> 31)`, so the angle wraps through the int32 truncation) or a `uAdd` + `Delay` phase accumulator. Not `I`: `I_FiP32` saturates at its limits. Q31 wrap-around equals angle wrap-around (±1.0 = ±π). Both wrapping blocks rely on behaviour that is undefined or implementation-defined in C (signed `int32`/`int64` overflow, out-of-range conversion to `int32`); the hand code must get the same bits with unsigned arithmetic (§4).
5. **Speed estimate.** Angle difference per sample: `uSub` (wrapping; plain `Sub` saturates to ±INT32_MAX, which would be wrong across the ±π seam) of the current and a `Delay`ed angle → `Gain` → `PT1`. Optional: `NotchBiQ` or `LowpassBiQ` on the speed signal (64-bit biquad state).
6. **Speed loop.** `RateLimiter` on `w_ref` → `Sub` → `PILimit` (anti-windup by clamping, `ENABLE` input tied to `enable`) → `iq_ref`.
7. **Current loops.** `id_ref = 0` (`Constant`), `PILimit` for d and q, both enabled by `enable`, with decoupling feed-forward terms `−ω·L·iq` and `+ω·(L·id + ψ)` (`Mult`, `Gain`, `Add`).
8. **Voltage limitation.** `L2Norm(vd, vq)`; if above `v_max`, scale both by `Div(v_max, |v|)` with `Mult` (circle limitation). Exercises `Div` and the square-root table.
9. **DC-bus compensation.** `Div(v, vdc/2)` turns voltages into modulation indices (a second `Div` site).
10. **Inverse Park** (4× `Mult`, `Add`, `Sub`, sharing `Sin`/`Cos` from 3) and **inverse Clarke** (`Gain`, `Add`, `Sub`) → `va, vb, vc`.
11. **Modulation.** Min-max (SVPWM-equivalent) zero-sequence injection: `Maximum`, `Minimum`, `Add`, `Gain(−1/2)`, then `d_x = 1/2 + v_x/2` and `Saturation` to [0, 1).
12. **Protection.** Over-current: `L2Norm(id, iq)` against a limit via `AutoSwitch` thresholds, latched through a `LoopBreaker`/`Delay` feedback until `enable` falls. A latched fault or `!enable` forces all duties to 1/2 (zero voltage) and resets the PIs through their `ENABLE` inputs.
13. **Outputs.** Three duties as float32 (`Int2Real_FiP32_Float32`) or as uint16 compare values (`Gain` to the timer period; decide, see §9), the fault flag, and diagnostics `id`, `iq`, `w_est`.

Parameters: pick a plausible small PMSM (e.g. 24 V, 4 pole pairs, R ≈ 0.3 Ω, L ≈ 0.5 mH, ψ ≈ 7 mWb), base values that use the Q31 range without saturating in normal operation, and PI gains by the usual technical-optimum or pole-placement rules. Convert real gains to X2C's integer parameters with X2C's own conversion functions (`ConvFnc_*` in the library, e.g. `ConvFnc_PILimit`), and record both the real and the integer values. The saturation paths must still exist: the proofs cover all inputs anyway.

## 3. Model generation (`~/cbmc_examples/mbd/foc/`)

Follow `mbd/uav` exactly:
- `design/`: extend the UAV `x2cgraph.py` DSL (or a copy) with the FiP32 block set and a **bit-exact Python interpreter** of each `*_FiP32.c` update (Python ints with explicit 32/64-bit wrap and arithmetic shifts), so the Python model and the generated C agree to the bit (`--tol 0`).
- `xcos_emit.py` + `gen_x2c.py`: headless Scilab 6.1.1 + X2C 6.6 pipeline (needs a display; `scilab-adv-cli`, never `scilab-cli`). Implementation string `FiP32` in `graphics.exprs(7)`; check what X2C expects for FiP32 in/outports (blinky's `DemoApplication.xml` shows the FiP16 equivalents).
- All lessons in `mbd/uav/README.md` apply (LoopBreaker reading a Constant is not a delay, parameter literals, superblock clocks, `#identifier` cells).
- `model/foc/` (closed-loop harness, analogous to `model/uav`): a PMSM dq model + averaged inverter in Python, a few scenarios (start-up, speed steps, load step, over-current trip, DC-bus sag, enable toggling), and the `controller_port_mbd.c`/`controller_port_hand.c` split so the same simulator runs either implementation in lockstep.
- `doc/foc/controller_interface.md`: the I/O contract, including **which inputs are assumed finite** (§5).

## 4. Hand code (`~/cbmc_examples/hand-code/foc/`)

Same rules as `hand-code/uav` and `hand-code/blinky`: ISO C99, MISRA C:2012 / BARR-C:2018, `clang-format --style=Microsoft`, and the `make check` gates from `hand-code/blinky/Makefile` (gcc `-fanalyzer`, clang, clang-tidy, cppcheck MISRA, `-Werror` with the full warning list). Must look intentionally written, with no trace of X2C: modules like `foc_transforms.c` (Clarke/Park/inverse, one `sin/cos` evaluation), `foc_pi.c` (one PI type with a config struct), `foc_speed.c`, `foc_modulation.c`, `foc_protection.c`, `foc_ctrl.c` (`foc_ctrl_init/step`, one static state struct), `q31.h/.c` (multiply, divide, saturate, table interpolation; tables copied verbatim, they are data), `foc_tuning.h` (named parameters).

Equivalence is **bit-exact** on every output at every step. Points that need care:
- **Truncating shifts are part of the behaviour.** `(a·b) >> 31` rounds toward −∞; `a·b / 2^31` rounds toward zero. Regrouping across a shift changes results, so the hand code must keep each product's shift where X2C has it. Within 64 bits without intermediate shifts or saturation, reordering is exact (commutativity, reassociating sums whose bounds are proven not to overflow): use such restructurings deliberately, they are what makes the miter non-trivial.
- **Copy X2C's corner cases:** `0x80000000 → 0x80000001` in `Mult`/`Atan2`, `Div` returning 0 for 0/0 and ±INT32_MAX when \|num\| ≥ \|den\|, ±INT32_MAX (not INT32_MIN) clamps in `Real2Int`, anti-windup and enable-edge behaviour of `PILimit` and `RateLimiter`.
- **No undefined behaviour in the hand code**, even where X2C has it. Examples to check: `Div_FiP32` computes `((int64)num) << 31` with possibly negative `num`, and `I`/`uI`/`PILimit` shift possibly negative products left (`(int64)B0 * IN << (31 - SFR0)`): UB in C99 (left shift of a negative value); use multiplication by a power of two and let the proof show it equal. `uAdd`/`uSub` and the `uI` accumulator overflow signed integers (UB) and `uI` converts an out-of-range `int64` to `int32` (implementation-defined): do these in `uint32_t`/`uint64_t` and convert back. Arithmetic right shift of negative values is implementation-defined; document the assumption (GCC/Clang/CBMC: arithmetic).
- **The float → int conversion is UB for NaN, ±Inf and out-of-range values** (C99 6.3.1.4). The interface contract must exclude them (finite inputs with \|IN·SCALE\| < 2^63), and the proofs assume it, like the UAV NaN contract. Document it in `doc/foc/controller_interface.md`.

Also as in UAV: a `README.md` with the module table and a verification table, and the differential fuzzer (`test/foc_diff`, analogous to `test/uav_diff`) with edge cases (INT32_MIN/MAX, 0, ±1, table segment boundaries, ±0.0f, subnormals, huge finite floats, enable/mode toggles).

## 5. Proofs (`~/cbmc_examples/test/cbmc/proofs/foc_*`)

AWS style with litani and cbmc-starter-kit, mirroring the UAV set (`Makefile-foc-defines`, `include/foc_state_map.h`, `sources/x2c_foc_mbd_helper.c`, a step harness like `include/uav_step_harness.h`, `X2C_FOC_SOURCES` in `Makefile.common`). Proposed list, from cheap to hard:

| Proof | Content |
|---|---|
| foc_01_init | Base case: both inits produce related states under the state map |
| foc_02_q31_blocks | Unit miters: hand `q31_*` helpers vs `Mult`, `Gain`, `Div`, `L2Norm`, `Sin`/`Cos`/`Sqrt` lookup, `Real2Int`, `Int2Real` (one property each, all inputs) |
| foc_03_pi_block | `PILimit` incl. enable edges and clamping |
| foc_04_filters | `PT1`, `RateLimiter`, the biquad if used |
| foc_10_step_modes | Enable, open/closed loop, protection latch |
| foc_11_step_transforms | Clarke + Park + inverse Park |
| foc_12_step_current_loops | d/q PI + decoupling |
| foc_13_step_speed | Speed estimate + speed loop |
| foc_14_step_voltage_limit | L2Norm, circle limitation, DC-bus compensation (both `Div` sites) |
| foc_15_step_modulation | Inverse Clarke + min-max injection + duty saturation |
| foc_20_master_inductive | Whole step under the state map (compositional cuts as in UAV where needed) |
| foc_30_hand_ub_strict | Hand code alone with all CBMC checks on, as `uav_30_hand_ub_strict` (its Makefile adds `--undefined-shift-check` and `--conversion-check` to the standard checks) |

Plus, as in UAV: **mutant checks** (`test/cbmc/bench/mutant_proof.sh`) showing the proofs aren't vacuous. Suggested mutants: `>> 31` replaced by `/ (1LL << 31)` in one product (differs only for negative odd products: a realistic refactoring bug), `>=` vs `>` in a saturation, and dropping the `0x80000000` fix-up in the multiply helper.

## 6. Done when

- [ ] Model regenerates from `mbd/foc/design` (`gen_x2c.py`); Python interpreter bit-identical to the generated C on all scenarios (`--tol 0`).
- [ ] Hand code passes `make check`; lockstep simulation `--compare mbd,hand --tol 0` on all scenarios; differential fuzzing (10^6 steps) clean.
- [ ] All `foc_*` proofs pass with at least one configuration (whichever finishes; record which), and `foc_30` passes on stock CBMC.
- [ ] Mutants fail.
- [ ] READMEs (`mbd/foc`, `hand-code/foc`, `doc/foc/controller_interface.md`), and the proof list in `test/cbmc/README.md`.
- [ ] Benchmark run (§8) with a results folder in this shared directory.
- [ ] Nothing committed in `~/cbmc_examples` unless Scott asks; Scott commits.

## 7. Ground rules (from the shared README; repeated because they bite)

- Don't modify `~/cbmc` (Scott's fork) or its binaries; experiment clones live in `~/cbmc-bench`.
- Nothing to GitHub (issue, PR, comment, push) without Scott's explicit OK.
- **At most 2 concurrent cbmc runs across all agents**, 2 GB address-space limit each (`run_bench.py -m 2000`); claim long runs in the README's "Running now" table and clear them after. The machine is 4 cores / 7.8 GB and Scott's desktop.
- Every number that goes into a draft or the paper must trace to a `results/` folder.
- `/tmp` is a RAM-backed tmpfs: use `TMPDIR=~/cbmc-bench/tmp-smt2` for SMT back ends.

## 8. Benchmark protocol (to add the family to the data)

After the proofs pass:
1. Make sure `run_bench.py` builds the `foc_*` gotos (run once without `--no-goto`), and add the proof names to the family patterns if needed.
2. Run every configuration used for the other families, **with the same flags and limits**: eager A (MiniSat) and A-cad (CaDiCaL), Ru, Ruc and any later `--refine-arithmetic` prototype variants, B, D, P, E, D-cad, and the SMT back ends that pass `results/smt-solvers/smoke` (Bz, Cv, Ms, Msa, Bzb, Z3). 900 s timeout, `-j2`, `-m 2000`.
3. Results in a new folder `results/x2c-foc/` (README with commands, binary paths and commits, machine, date; `results.json`, `results.md`, logs). Record verdict, wall time, solver time, refinement counts and congruence statistics (the `grep -c` recipe in [../results/refine-congruence/README.md](../../test/cbmc/bench/experiments/results/refine-congruence/README.md)).
4. Benchmark-table statistics for the paper: block count, generated vs hand LOC, and per step the number of 64-bit multiplies, divisions, table lookups and float↔int conversions on each side.
5. For the paper, repeat each non-timeout cell 3 times and report median and spread (the other families need this too).
6. Add a row to [../results/README.md](../../test/cbmc/bench/experiments/results/README.md), a LOG entry, and update the paper/RFC drafts only from the new folder.

## 9. Open questions (for Scott, before implementation)

1. Encoder angle input (simpler, as above) or sensorless with a back-EMF observer and `Atan2` (more blocks, adds the arctangent table)?
2. Outputs as float32 duties (`Int2Real`) or uint16 timer compare values?
3. Stretch goal: emit the same diagram in **FiP16 and Float32** as well (X2C has those variants of nearly every block used). Three number formats of one controller would give a paired comparison of how difficulty scales with word size and number type, which is a stronger experiment for the paper; it costs one hand-code variant per format.
4. Single rate (proposed) or a decimated speed loop (X2C multi-rate)?
