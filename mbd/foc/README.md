# mbd/foc

A PMSM field-oriented controller (encoder angle, speed loop, d/q current loops, voltage-circle limitation,
min-max modulation, over-current latch) as an X2C Free 6.6 **FiP32 (Q31)** model, generated from a Python
script exactly like [`mbd/uav`](../uav), together with the C code X2C generates. The interface is specified
in [`doc/foc/controller_interface.md`](../../doc/foc/controller_interface.md); the plant and harness live in
[`model/foc`](../../model/foc).

- `design/`
  - `x2cgraph.py`: DSL over the FiP32 block set plus a **bit-exact integer interpreter**: every block update
    copies `$X2C_ROOT/Library/*/Controller/src/*_FiP32.c` (Python ints, explicit int32/int64 wrap,
    arithmetic shifts, C truncating division, float32 via numpy, the Sin/Sqrt tables read from
    `Controller/Common/*_Data.c`). It also ports X2C's parameter conversion (`getQFormat`, `getQx32Value`,
    `ConvFnc_*_FiP32`) for design time.
  - `foc_ctrl.py`: the controller, bases, gains, I/O lists and `make_py_controller()`. `python3 foc_ctrl.py`
    prints block counts, bases and real/integer gains.
  - `xcos_emit.py`, `gen_x2c.py`: graph to Scilab script to `.zcos`, then X2C transformation and code generation
    (headless Scilab 6.1.1, display needed; `X2C_Root` is passed to Scilab).
  - `x2c_order.py`: block order and integer parameter literals read back from `X2C.c`; the interpreter
    uses both, so it equals the generated C.
  - `gen_io.py`: writes `model/foc/foc_ctrl_io.h` and `controller_port_mbd.c`.
  - `check_py_vs_c.py`: lockstep, bit-for-bit check of the interpreter against the compiled C.
- `model/foc_ctrl.zcos`: generated Xcos model (rebuild from `design/`, don't edit).
- `generated/`: `X2C.c/.h`, `RamTable.*`, `FlashTable.*` as X2C emitted them (LF line endings).

## Regenerating and verifying

```sh
cd mbd/foc/design
python3 gen_x2c.py          # .zcos + C code (an Xcos window opens for ~10 s); ~1 min
python3 gen_io.py           # only if INPUTS / OUTPUTS changed
cd ../../../model/foc && make lib                       # build/libfoc_ctrl_mbd.so
python3 ../../mbd/foc/design/check_py_vs_c.py           # 250k steps, py == C bit for bit
python3 sim.py all --ctrl mbd && python3 sim.py all --compare py,mbd --tol 0
```

Needs Scilab 6.1.1 with X2C 6.6 (`SCILAB` env var overrides the default path; `X2C_ROOT`, default
`~/Documents/X2C`). Scilab 2027 does not work with X2C 6.6. `model/*.sce` and `model/foc_ctrl.xml` are git-ignored.

## The controller

120 graph blocks (7 inports, 7 outports, 6 constants); X2C emits 100 `*_Update` calls.

| block type | n | | block type | n |
|---|---|---|---|---|
| Add | 14 | | Mult | 12 |
| Gain | 13 | | Saturation | 7 |
| Real2Int / Int2Real | 4 / 6 | | Sub | 6 |
| Inport (f32 4, q31 1, bool 2) | 7 | | AutoSwitch | 6 |
| Outport (f32 6, bool 1) | 7 | | Constant (+ Constant_Bool 1) | 5 + 1 |
| PILimit | 3 | | Div | 3 |
| And | 3 | | Bool2Q31 (TypeConv) | 3 |
| L2Norm | 2 | | Maximum / Minimum | 2 / 2 |
| Not | 2 | | Or, Q312Bool | 1, 1 |
| Delay / Delay_Bool | 1 / 1 | | LoopBreaker_Bool | 1 |
| PT1, RateLimiter, uI, uSub | 1 each | | Sin, Cos, Negation | 1 each |

Superblocks (scopes): `inp`, `prot`, `clarke`, `angle`, `park`, `speed`, `curr` (`curr/w`), `vlim`, `mod`.

Bases: I_B = 20 A, V_B = Vdc_B = 32 V, W_B = 600 rad/s (mechanical), angle 1.0 = pi, Ts = 50 us.
Normal operation uses at most 0.2 pu of current and 0.45 pu of voltage; the clamps (0.95 pu currents,
vdc in [0.1, 0.999], |w_ref| <= 0.9) exist for the proofs and for out-of-range inputs.

Design (real) and the integers X2C writes (the right column quotes the literals in `generated/X2C.c`; X2C's conversion runs in a slightly different precision
than `x2cgraph.convert`, so the last bits differ, e.g. `uI` b0 82027862 vs 82027833; the interpreter uses X2C's):

| block | real | X2C integers |
|---|---|---|
| speed PI (`curr/w/pi`) | Kp 4.039 (pu/pu), Ki 352.5 /s; 25 Hz, zeta 0.9 on w' = 70 iq (J = 2e-5) | see `X2C.c` (b1 Q28, b0 Q31) |
| d/q PI | Kp 2.083 pu (= L/(2 Ta) Ib/Vb, Ta = 1.5 Ts = 3.33 ohm), Ki 1250 /s (Ti = L/R) | b1 1118479277 Q29, b0 134217728 Q31 |
| speed PT1 | 80 Hz zoh | a0 -2094184085, b0 53299563 (Q31) |
| speed gain | pi/(Ts p W_B) = 26.18 | Q26 |
| open-loop angle `uI` | Ki = p W_B / pi = 763.9 /s | b0 82027862 Q31 |
| ramp `RateLimiter` | 0.2 s full scale (3000 rad/s^2) | RateUp = RateDown = 536871 |
| decoupling | p W_B L I_B / V_B = 0.75, p W_B psi / V_B = 0.525 | Gain Q31 |
| modulation (`vmax`, `v*_k`) | 0.95 / sqrt(3) | 1177858274 Q31 |
| over-current | 12 A = 0.6 pu on L2Norm(id, iq) through `AutoSwitch` | |

Flying restart: the speed-command `RateLimiter` has an `Init` input (its output on the rising edge of `Enable`;
while `Enable` is low it passes `w_ref` through). It is wired to `w_est`, which keeps tracking the encoder while the
controller is disabled (the Delay/uSub/PT1 chain has no enable). So after a trip or an enable toggle the ramp starts at
the coasting speed and the speed error is about zero; the speed and current PIs still restart from 0 (the psi*w
decoupling term already supplies the back-EMF voltage; measured restart peak |i| is 1.5-2 A). No new blocks: the
block count and types are unchanged, only the `Init` wire moved from the constant `zero` to `w_est`. The `speed`
superblock is built before `angle` in `foc_ctrl.py` so `w_est` exists; X2C orders `PT1` (w_est) before the
`RateLimiter` in `X2C_Update_1` because of the data dependency, so the ramp starts from the current sample's estimate
(no algebraic loop: `w_est` depends only on `theta_enc`; the `Enable` still comes from the previous-sample latch).
The `uI` (open-loop angle) keeps `theta_enc` as its Init.

Design notes: the unit-disc trick. `Div(vmax, |v|)` saturates to INT32_MAX when |v| <= vmax, so it is
both the "limit only if above" test and the scale; the same `vmax` (= 0.95 vdc/sqrt(3)) is the denominator of
the DC-bus compensation, so modulation indices come out in [-1, 1] and duty = 1/2 + 0.95/sqrt(3) m'.
`AutoSwitch` with equal thresholds is the only comparator X2C FiP32 has; `Bool2Q31`/`Q312Bool` bridge it to
the Bool logic. The latch is `fault = enable and (over or fault_prev)` with `fault_prev` a `LoopBreaker_Bool`.

## Things learned (FiP32, in addition to the UAV list)

All of [`mbd/uav/README.md`](../uav/README.md#things-learned-getting-x2c-to-run-from-a-script) applies. New:

- Implementation strings: `FiP32` for most blocks, `Float32_FiP32` (Real2Int), `FiP32_Float32` (Int2Real),
  `Bool_FiP32` / `FiP32_Bool` (TypeConv), `Bool` (And/Or/Not/Constant/LoopBreaker/Delay), ports `int32`,
  `bool`, `float32`. Interface function names are truncated: `x2c_Real2I`, `x2c_Int2Re`.
- Mask parameters are real values; X2C converts them in `ConvFnc_*` (Q format by `getQFormat`, `b0 = Ki Ts`
  for `PILimit`/`uI`). `PILimit`/`uI`/`RateLimiter`/`PT1`/`Delay` take a clock (they carry `ts_fact`).
- `Mult_FiP32` writes the `0x80000001` fix-up back into its *input* (`IN1` is `*block->In1`), so it modifies
  the source block's output; the interpreter does the same.
- `Delay` is not a loop breaker in the execution order, only a delay of its input; feedback needs a `LoopBreaker`.
  A `Delay_Bool` fed by a `Constant_Bool` true gives a "not first sample" flag (false on the first step).
- `AutoSwitch` `Status` initialises to a RamTable address, so unequal thresholds would depend on init; equal
  thresholds avoid it.
- X2C's Sin/Cos table is indexed by the top 8 bits of the *unsigned* angle (table covers the full circle,
  1.0 = pi); `Cos` computes `0x40000000 - in`, which is a signed overflow for some inputs.
- `Sin_Data.c` and `Sqrt_Data.c` must be compiled along with `CommonFcts.c` (`model/foc/Makefile` does).
- `Int2Real` of INT32_MAX is exactly 1.0f; the duty saturation is 1 - 2^-20 so a float duty stays below 1.
- Real2Int on out-of-range floats is undefined behaviour; gcc/x86-64 gives INT64_MIN (clamped to -INT32_MAX).
