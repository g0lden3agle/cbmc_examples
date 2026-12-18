# FOC controller interface

This spec covers the C interface between the PMSM simulation harness (`model/foc/sim.py`) and a controller
implementation. Two implementations exist or are planned:

- **mbd**: the X2C-generated FiP32 code (`mbd/foc/generated/`), with the adapter `model/foc/controller_port_mbd.c`.
- **hand**: a hand-written refactor in `hand-code/foc/` (see its [README](../../hand-code/foc/README.md)) that must behave *exactly* like the mbd one. CBMC is
  used to prove that.

The controller is a field-oriented current/speed controller for a permanent-magnet synchronous motor
(24 V bus, 4 pole pairs, Rs 0.3 ohm, Ld = Lq = 0.5 mH, psi 7 mWb) with an encoder angle input, running at
20 kHz. All signals are Q31 per unit inside; float32 and the encoder's Q31 angle only appear at the interface.

Source of truth: `mbd/foc/design/foc_ctrl.py`. Its `INPUTS` / `OUTPUTS` lists generate the C header
(`gen_io.py`), the diagram's ports (`gen_x2c.py`) and the harness's ctypes structs. If they change, this
document needs updating too.

## 1. Files and functions

`model/foc/foc_ctrl_io.h` is generated; do not edit it.

```c
#define FOC_CTRL_TS 50e-6f
#define FOC_CTRL_N_INPUTS 7
#define FOC_CTRL_N_OUTPUTS 7

typedef struct { float ia, ib, vdc, w_ref; int32_t theta_enc; uint8_t enable, closed_loop; } foc_ctrl_in_t;
typedef struct { float duty_a, duty_b, duty_c, id, iq, w_est; uint8_t fault; } foc_ctrl_out_t;

void foc_ctrl_init(void);
void foc_ctrl_step(const foc_ctrl_in_t *in, foc_ctrl_out_t *out);
int  foc_ctrl_n_inputs(void);
int  foc_ctrl_n_outputs(void);
```

(See the header for the field-by-field declaration and padding-free order.) `foc_ctrl_init()` sets every
state to its power-on value; `foc_ctrl_step()` runs one sample, reads only `*in`, writes every field of
`*out`, keeps its state in static storage, and does no I/O, allocation or libm calls. Single instance, not
reentrant. Build: `cd model/foc && make lib IMPL=mbd|hand`.

## 2. Timing and initialisation

| item | value |
|---|---|
| sample time | Ts = 50 us, every input sampled once per call |
| latency | none: outputs depend on the current step's inputs (direct feed-through), except the speed estimate (PT1) and the integrators |
| power-on | all states 0; the first step after init has `w_est` raw increment forced to 0 (the angle difference needs one previous sample) |

## 3. Inputs

| field | unit | scaling inside | clamp (per unit) | meaning |
|---|---|---|---|---|
| `ia`, `ib` | A | `Real2Int` scale 1/20 A, i.e. 1.0 pu = 20 A | +-0.95 (+-19 A) | phase currents (ic = -ia-ib) |
| `vdc` | V | 1.0 pu = 32 V | [0.1, 0.999] (3.2 .. 31.97 V) | DC-bus voltage |
| `w_ref` | rad/s | 1.0 pu = 600 rad/s (mechanical) | +-0.9 (+-540 rad/s) | speed command, rate-limited at 3000 rad/s^2 inside |
| `theta_enc` | Q31 | 1.0 = pi: `INT32_MIN..INT32_MAX` = [-pi, pi) | none (wraps) | electrical rotor angle of the d-axis |
| `enable` | 0/1 | any non-zero is 1 | | 0 forces duties 1/2, resets PIs, clears the fault latch |
| `closed_loop` | 0/1 | any non-zero is 1 | | 1: transform angle = `theta_enc`; 0: open-loop start-up angle |

Angle convention: X2C's `Sin`/`Cos` tables use `int32` Q31 with 1.0 = pi, which is exactly the interface's
convention, so no conversion is needed. `uSub` of two angles wraps modulo 2^32 = 2 pi.

`Real2Int` computes `(int64)(float32)(IN * scale)` and clamps to +-INT32_MAX. The parameters are
printed in `X2C.c` as float literals (`scale = 2^31 / base`).

## 4. Outputs

| field | unit | meaning |
|---|---|---|
| `duty_a/b/c` | - | `Int2Real` of the Q31 duty. Range [0, 1 - 2^-20] (the saturation limit is below 1.0f on purpose, so a float duty is strictly below 1). Exactly 0.5f when disabled or faulted |
| `id`, `iq` | A | measured currents in the transform frame (rotor frame in closed loop, open-loop frame otherwise); `Int2Real` with 1.0 pu = 20 A |
| `w_est` | rad/s | mechanical speed from `theta_enc` differences, PT1 80 Hz; 1.0 pu = 600 rad/s |
| `fault` | 0/1 | latched over-current; 1 only if `enable` is 1 |

## 5. Behaviour

Per-unit bases: I_B = 20 A, V_B = Vdc_B = 32 V, W_B = 600 rad/s mechanical, angle 1.0 = pi.

- Clarke (amplitude invariant), Park with one `Sin`/`Cos` evaluation shared by Park and inverse Park.
- Angle: `closed_loop` selects `theta_enc`, otherwise an open-loop angle, the `uI` integral of the rate-limited
  `w_ref` (x pole pairs), initialised to `theta_enc` when the controller becomes active (so hand-over is
  seamless). `uI` is the wrapping integrator.
- Speed PI (`PILimit`, output limit +-8 A) on the rate-limited reference, output = q-current reference;
  d-current reference 0. Current PIs have output limit +-vmax with anti-windup clamping, plus decoupling feed-forward
  (-w L iq, w (L id + psi)).
- Circle limitation: `vmax = 0.95 vdc / sqrt(3)`; if |v| > vmax both components are scaled by `vmax / |v|`
  (`L2Norm`, `Div`, `Mult`). DC-bus compensation divides by `vmax`; duty = 1/2 + 0.95/sqrt(3) * (v + zero-sequence),
  zero-sequence = -(max+min)/2 (min-max injection), saturated to [0, 1 - 2^-20].
- Protection: |(id,iq)| >= 0.6 pu (12 A) sets the latch (`fault` is 1 in that same step); the latch holds
  until `enable` is 0. When `enable` is 0 or `fault` is 1: duties are 1/2 in that same step and the three PI
  blocks are disabled (output 0, state re-initialised on the next enable).
- Flying restart: on (re-)activation the speed-command ramp starts from the estimated speed `w_est`, which tracks
  the encoder while the controller is disabled, so enabling on a spinning rotor does not brake it first (the speed
  and current PIs restart from 0). At standstill `w_est` is 0 and the behaviour is the plain start-up from zero.
- The open-loop ramp and angle integrator are reset one step after a fault (they use last step's latch, to
  avoid an algebraic loop).

## 6. Input contract (what the proofs assume)

For every input value the behaviour is defined and bit-reproducible **except** the float to integer
conversion in `Real2Int`:

- `ia`, `ib`, `vdc`, `w_ref` must be **finite** and `|IN * scale| < 2^63` (i.e. |ia|, |ib| < 8e10 A,
  |vdc| < 1e11 V, |w_ref| < 2.6e12 rad/s). NaN, infinities and larger values make `(int64)` of the float
  undefined behaviour (C99 6.3.1.4). The hand code and the CBMC proofs assume the contract; the Python
  interpreter models x86-64 `cvttss2si` (result INT64_MIN, i.e. clamped to -INT32_MAX) outside it, so
  `check_py_vs_c.py` can still compare gcc output there, but nothing is claimed for it.
- `theta_enc`, `enable`, `closed_loop`: no restriction (every int32; any uint8, non-zero = true).
- Internal undefined behaviour in the X2C C code that the generated model reaches (signed overflow in the
  `uAdd`/`uSub`/`uI` accumulators, left shift of negative values in `uI`/`PILimit`/`Div`, `Mult` rewriting
  its input) is part of the reference behaviour as gcc -O2 compiles it (two's-complement wrap, arithmetic
  right shift). A hand implementation must reproduce the same bits without undefined behaviour (unsigned
  arithmetic, multiplication by powers of two).

## 7. Equivalence contract (for the hand-coded refactor)

For every input sequence meeting section 6, `hand` must produce the same bits in every output field at every
step after `foc_ctrl_init()`. X2C FiP32 semantics that matter (see `mbd/foc/design/x2cgraph.py`, which copies
the library C line by line):

- `Add`/`Sub`/`Gain`/`PT1`/`Real2Int` clamp to +-INT32_MAX (never INT32_MIN); `Mult` is `(a*b) >> 31` after
  mapping INT32_MIN to INT32_MIN+1 (in place, in the source signal).
- Shifts are arithmetic and round toward minus infinity; `Div` is `(num << 31) / den` with C truncating
  division, and returns 0 for 0/0 and +-INT32_MAX when |num| >= |den|.
- `Sin`/`Cos`/`L2Norm` use the 257-entry tables with `lookupTableInt32` (`Cos` indexes `0x40000000 - in`).
- `uSub` and the `uI` output wrap modulo 2^32; `AutoSwitch` keeps its previous branch between thresholds
  (here both thresholds are equal, so it never does).
- `PILimit` (b0 = Ki Ts, b1 = Kp, Q formats in `X2C.c`): `y = (b1 u >> sfr1) + (i_old >> 31)` limited, clamping
  anti-windup on `u`'s sign, `i_old` is Q62.
- `LoopBreaker`s run first; the parameters are the integers in `X2C.c`.

Checks: `python3 mbd/foc/design/check_py_vs_c.py` (Python interpreter vs generated C, 250k steps) and
`python3 sim.py all --compare py,mbd --tol 0` / `--compare mbd,hand --tol 0` in `model/foc`.
