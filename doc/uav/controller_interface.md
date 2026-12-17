# UAV controller interface

This spec covers the C interface between the UAV simulation harness (`model/uav/sim.py`) and a controller
implementation. Two implementations are planned:

- **mbd**: the X2C-generated code (`mbd/uav/generated/`), with the adapter `model/uav/controller_port_mbd.c`.
- **hand**: a hand-written refactor in `hand-code/uav/` that must behave *exactly* like the mbd one. CBMC
  is used to prove that.

The controller follows Beard & McLain, *Small Unmanned Aircraft: Theory and Practice*, as the
"autopilot + state estimator + path follower" boxes of the book's Fig. 1.1. The path manager (Ch 11) and the
path planner (Ch 12) stay in the harness and reach the controller through the `path_*` inputs.

Source of truth: `mbd/uav/design/uav_ctrl.py`. Its `INPUTS` / `OUTPUTS` lists generate the C header
(`gen_io.py`), the X2C diagram's in- and outports (`gen_x2c.py`) and the harness's ctypes structs. If they
change, this document needs updating too.

## 1. Files and functions

`model/uav/uav_ctrl_io.h` is generated; do not edit it.

```c
#define UAV_CTRL_TS 0.01f
#define UAV_CTRL_N_INPUTS 42
#define UAV_CTRL_N_OUTPUTS 19

typedef struct { float gyro_x; ... float true_Vg; } uav_ctrl_in_t;      /* table 3 order */
typedef struct { float delta_e; ... float ref_theta; } uav_ctrl_out_t;  /* table 4 order */

void uav_ctrl_init(void);
void uav_ctrl_step(const uav_ctrl_in_t *in, uav_ctrl_out_t *out);
int  uav_ctrl_n_inputs(void);   /* == UAV_CTRL_N_INPUTS  */
int  uav_ctrl_n_outputs(void);  /* == UAV_CTRL_N_OUTPUTS */
```

- The structs are the ABI. They contain only `float` fields, in exactly the order of the tables below, with
  no padding. The harness loads `build/libuav_ctrl_<impl>.so` with ctypes and checks the two counts before
  its first call.
- `uav_ctrl_init()` sets every state to its power-on value, so calling it again restarts the controller.
- `uav_ctrl_step()` runs one sample. It reads only `*in`, writes every field of `*out`, and keeps its state
  in static storage. It does no I/O and no dynamic allocation, and it calls nothing outside `<math.h>`.
- An implementation is single-instance and not reentrant. That mirrors the generated code's global
  `x2cModel`.

Build: `cd model/uav && make lib IMPL=mbd|hand`, then `python3 sim.py <scenario> --ctrl mbd|hand`. For
`IMPL=hand`, the Makefile compiles every `hand-code/uav/*.c`, and those files must implement this header.

## 2. Timing and initialisation

| item | value |
|---|---|
| sample time | `Ts` = 0.01 s, every input sampled once per call (X2C model sample time, `X2C_Update_1`) |
| first call | Filters and the EKF initialise from the **first** step's measurements (`first_sample` register) |
| sensor rates | IMU, pressure: every step. GPS: 1 Hz, held between fixes. A changed GPS sample counts as a new fix |
| output latency | none: outputs depend on the current step's inputs (direct feed-through) |

On the first step after init, the controller takes:

- the low-pass filter outputs from the raw measurements (eq. 8.3 with y₀ = u₀);
- the EKF roll and pitch from the accelerometer, with φ₀ = atan2(−a_y, −a_z) and θ₀ = asin(a_x/g), and
  P₀ = (10°)²·I;
- the GPS smoother state from the GPS sample.

The throttle PIs (airspeed in SLC, energy in TECS) start with the trim throttle as their first output
(PILimit initHandling 1). The other PIs start with a zero integrator.

## 3. Inputs (`uav_ctrl_in_t`)

All values are SI and use the NED frame; angles are in radians. Altitude is h = −p_d, measured above the
ground (launch) level. The `(n.m)` references point to equations in the book.

| # | field | unit | meaning |
|---|---|---|---|
| 0 | `gyro_x` | rad/s | rate gyro x (7.4) |
| 1 | `gyro_y` | rad/s | rate gyro y |
| 2 | `gyro_z` | rad/s | rate gyro z |
| 3 | `accel_x` | m/s² | accelerometer x, specific force (7.2) |
| 4 | `accel_y` | m/s² | accelerometer y |
| 5 | `accel_z` | m/s² | accelerometer z |
| 6 | `static_pres` | Pa | absolute pressure, ground-referenced: ρ g h_AGL (7.8) |
| 7 | `diff_pres` | Pa | differential (pitot) pressure: ρ V_a² / 2 (7.9) |
| 8 | `gps_n` | m | GPS north (7.15), held between fixes |
| 9 | `gps_e` | m | GPS east (7.16) |
| 10 | `gps_h` | m | GPS altitude. Unused by this estimator, kept for full-state filters |
| 11 | `gps_Vg` | m/s | GPS ground speed (7.22) |
| 12 | `gps_course` | rad | GPS course angle (7.23) |
| 13 | `mode_est` | – | ≥ 0.5: use the `true_*` inputs instead of the estimator (Ch 6 checks) |
| 14 | `mode_guide` | – | ≥ 0.5: follow the path inputs (Ch 10); otherwise track `cmd_h` / `cmd_chi` |
| 15 | `mode_lon` | – | ≥ 0.5: TECS (6.2); otherwise successive loop closure (6.1.2) |
| 16 | `cmd_Va` | m/s | commanded airspeed (all modes) |
| 17 | `cmd_h` | m | commanded altitude (`mode_guide` = 0) |
| 18 | `cmd_chi` | rad | commanded course (`mode_guide` = 0). Any value; wrapped internally |
| 19 | `path_type` | – | ≥ 0.5: orbit; otherwise straight line |
| 20–22 | `path_r_n/e/d` | m | line origin **r** (Alg. 5) |
| 23–25 | `path_q_n/e/d` | – | line direction **q**, a unit vector |
| 26–28 | `path_c_n/e/d` | m | orbit centre **c** (Alg. 6) |
| 29 | `path_rho` | m | orbit radius ρ > 0 |
| 30 | `path_lambda` | – | orbit direction: +1 clockwise, −1 counter-clockwise |
| 31 | `true_pn` | m | truth used when `mode_est` = 1: north position |
| 32 | `true_pe` | m | east position |
| 33 | `true_h` | m | altitude |
| 34 | `true_Va` | m/s | airspeed |
| 35 | `true_phi` | rad | roll |
| 36 | `true_theta` | rad | pitch |
| 37 | `true_chi` | rad | course |
| 38 | `true_p` | rad/s | roll rate |
| 39 | `true_q` | rad/s | pitch rate |
| 40 | `true_r` | rad/s | yaw rate |
| 41 | `true_Vg` | m/s | ground speed |

Mode and path-type flags are floats because X2C's ports are float32. The switch threshold is 0.5 with no
hysteresis (X2C AutoSwitch with Thresh_up = Thresh_down = 0.5). Truth inputs may be zero when
`mode_est` = 0, and path inputs may be anything when `mode_guide` = 0. The estimator runs in every mode, so
its state stays continuous when the modes switch.

## 4. Outputs (`uav_ctrl_out_t`)

| # | field | unit | meaning | range |
|---|---|---|---|---|
| 0 | `delta_e` | rad | elevator | ±45° |
| 1 | `delta_a` | rad | aileron | ±45° |
| 2 | `delta_r` | rad | rudder | ±45° |
| 3 | `delta_t` | – | throttle | 0 … 1 |
| 4 | `est_pn` | m | state used by guidance (estimate, or truth when `mode_est` = 1): north | |
| 5 | `est_pe` | m | east | |
| 6 | `est_h` | m | altitude | |
| 7 | `est_Va` | m/s | airspeed | |
| 8 | `est_phi` | rad | roll | [−π, π) |
| 9 | `est_theta` | rad | pitch | ±(π/2 − 0.01) |
| 10 | `est_chi` | rad | course | [−π, π) |
| 11 | `est_p` | rad/s | roll rate | |
| 12 | `est_q` | rad/s | pitch rate | |
| 13 | `est_r` | rad/s | yaw rate | |
| 14 | `est_Vg` | m/s | ground speed | |
| 15 | `ref_h` | m | altitude command after guidance | |
| 16 | `ref_chi` | rad | course command after guidance | [−π, π) |
| 17 | `ref_phi` | rad | roll command (course loop plus feedforward) | ±45° |
| 18 | `ref_theta` | rad | pitch command (altitude loop or TECS) | ±30° |

The actuator commands (0–3) feed the aircraft. Outputs 4–18 are telemetry: the harness logs and plots them,
and the path manager uses `est_pn/pe/h` to switch waypoints. They are part of the equivalence contract
(section 6), so a refactor must reproduce them as well.

## 5. Behaviour (what the blocks implement)

| scope | book | content |
|---|---|---|
| `est` | 8.3, (8.4)–(8.7) | LPF inversion of gyros, static pressure → h, differential pressure → V_a; GPS ground-speed LPF (8.14) |
| `est/ekf` | 8.9.1 (Alg. 4) | 2-state (φ, θ) EKF. Euler propagation of (8.21) with gyro-noise covariance; sequential scalar accelerometer updates (8.24), each gated by a χ²(1) test at 95 % (res²/S ≤ 3.84) |
| `est/gps` | idea of 8.10 | fixed-gain smoother. Between fixes, propagate p_n, p_e and χ with V_g and χ̇ = g/V_g tan φ (5.15); on a new fix, correct with gain 0.5 |
| `sel` | – | truth bypass (`mode_est`) |
| `guide/line` | Alg. 5, (10.8) | χ_c = χ_q − χ_∞ (2/π) atan(k_path e_py); h_c from (10.5) |
| `guide/orbit` | Alg. 6, (10.13), (10.18) | χ_c = φ_c + λ(π/2 + atan(k_orbit (d − ρ)/ρ)); h_c = −c_d; roll feedforward φ_ff = λ atan(V_g²/(ρ g)) |
| `lat` | 6.1.1 | course PI (6.12) → roll PD with p feedback (6.7) → aileron; yaw damper: washout r → rudder (6.4), Tustin |
| `lon` | 6.1.2 / 6.2 | SLC: altitude PI → pitch PD with q feedback → elevator; airspeed PI → throttle. TECS: energy PI → throttle, balance PI → pitch |

`python3 mbd/uav/design/uav_ctrl.py` prints the gains, computed from the Ch 5 transfer functions at trim
(V_a = 25 m/s, h = 100 m) using the book's design rules (6.1–6.3). The block parameters in
`mbd/uav/generated/X2C.c` are those values as X2C printed them, to 6 significant digits.

## 6. Equivalence contract (for the hand-coded refactor)

For every possible input sequence, `hand` must produce the **same bits** as `mbd` in every output field, at
every step after `uav_ctrl_init()`. The X2C Float32 block semantics that matter:

- All arithmetic is IEEE-754 binary32, evaluated in X2C's block execution order
  (`mbd/uav/generated/X2C.c`, `X2C_Update_1`). Avoid contraction into FMA (`-ffp-contract=off`), and
  remember that reassociating sums changes results.
- `Div`: division by zero yields ±FLT_MAX by the sign of the numerator, or 0 when the numerator is 0.
- `Sqrt` takes the square root of the absolute value.
- `uAdd` / `uSub` / wrap: the result is reduced into [−π, π) with `fmodf`, using X2C's float constants.
- `AutoSwitch` (status starts at input 3): use input 1 when `Switch ≥ Thresh_up`, input 3 when
  `Switch < Thresh_down`, and otherwise keep the previous status.
- `PILimit` (b0 = K_i Ts, b1 = K_p): y = b1 u + i_old is limited to [min, max]. Anti-windup works by
  conditional integration: `i_old += b0 u` is skipped while the output is saturated and u pushes it further
  in. On the first enabled call, initHandling 0 sets `i_old` = Init. initHandling 1 sets the first output to
  Init, saturated, so `i_old` = y − b1 u.
- `TF1`: evaluated as `t = b0*u_old; t += b1*u; t -= a0*y_old` (that order).
- `LoopBreaker`s (unit delays) all update first in each step, then everything else runs.
- Coefficients are the exact `float` literals in `X2C.c`, not the design values.
- Math library calls (`sinf`, `cosf`, `asinf`, `atan2f`, `sqrtf`, `fmodf`) are the platform's libm. The
  harness and CBMC must use the same model of them. For CBMC, the user-supplied stubs or CBMC's float
  library define what "the same" means.

The harness checks this numerically with `python3 sim.py all --compare mbd,hand --tol 0`. It also keeps a
float32 Python interpreter of the same graph (`--ctrl py`), which matches `mbd` bit for bit (section 7).

## 7. Verification hooks in the harness

| command | checks |
|---|---|
| `python3 sim.py --list` | scenarios and what each checks |
| `python3 sim.py all [--ctrl py\|mbd\|hand]` | closed-loop book scenarios (Ch 6, 8, 10, 11), exit code 0 iff all pass |
| `python3 sim.py all --compare py,mbd --tol 0` | lockstep on identical inputs, maximum output difference |
| `python3 sim.py <s> --plot / --animate` | visual inspection |
| `python3 sim.py <s> --log run.npz` | full log (truth, every input, every output) for offline replay |

`--compare` feeds the plant from the first controller listed and gives every controller identical inputs.
