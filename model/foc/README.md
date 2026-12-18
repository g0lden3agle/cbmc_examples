# model/foc

Closed-loop harness for a field-oriented PMSM controller, analogous to [`../uav`](../uav): a Python plant
(PMSM dq model, averaged three-phase inverter, DC bus, current sensors, incremental encoder) around a
controller that is the Python reference of the X2C diagram (`py`), the X2C-generated C (`mbd`, from
`../../mbd/foc`) or the hand-coded C (`hand`, from `../../hand-code/foc`), all behind `foc_ctrl_io.h`.
A float64 reference controller (`ref`) is included as a sanity check of the harness.

| file | content |
|---|---|
| `params.py` | motor (24 V, 4 pole pairs, Rs 0.3 ohm, L 0.5 mH, psi 7 mWb, J 2e-5, B 2e-5, Coulomb 2 mN m), sensors, trip/limit constants |
| `pmsm.py` | dq electrical and mechanical dynamics (RK4, 10 sub-steps per 50 us sample), Clarke/Park, averaged inverter, DC bus with sag profile |
| `sensors.py` | current sensors (float32, clip at +-40 A, optional noise), DC-bus measurement, encoder as Q31 electrical angle |
| `scenarios.py` | startup, speed_steps, load_step, overcurrent_trip, dc_bus_sag, enable_toggle with PASS/FAIL checks; thresholds in the `T` dict |
| `sim.py` | CLI: `--ctrl`, `--compare`, `--tol`, `--plot`, `--save-plots`, `--log`, `--list`, `--noise`, `--seed`, `--duration` |
| `ref_float_ctrl.py` | float64 FOC with the same I/O (`--ctrl ref`) |
| `test_pmsm.py` | plant vs closed forms: back-EMF, torque, short-circuit currents, no-load speed, energy balance, encoder Q31, transforms |
| `foc_ctrl_io.h`, `Makefile`, `controller_port_mbd.c` | C interface and library build (`make lib IMPL=mbd\|hand`) |

## Running

```sh
python3 sim.py --list
python3 sim.py all --ctrl ref                       # float64 reference, ~20 s
python3 sim.py all --ctrl py                        # float32 model of the X2C diagram
make lib IMPL=mbd && python3 sim.py all --ctrl mbd  # generated C (needs build/libfoc_ctrl_mbd.so)
python3 sim.py all --compare py,mbd --tol 0         # bit-exact lock-step (float32 bit patterns, ints exactly)
python3 sim.py load_step --plot                     # or --save-plots out/foc, --log run.npz
python3 -m pytest test_pmsm.py
```

Exit code 0 iff every check passes. With `--compare a,b` the first controller drives the plant, both get
identical inputs every step, and the first mismatching step/field and the maximum difference are reported.
`--tol 0` compares float32 outputs by bit pattern (so `-0.0 != 0.0`) and `fault` exactly.

## Interface and units

`ia, ib` [A]; `vdc` [V]; `w_ref` mechanical [rad/s]; `theta_enc` electrical angle as Q31
(INT32_MIN..INT32_MAX = [-pi, pi)); `enable`, `closed_loop` 0/1. Outputs: duties in [0,1) (1/2 = zero
voltage), `id, iq` [A], `w_est` mechanical [rad/s], `fault` 0/1. Clarke/Park are amplitude invariant,
`i_beta = (ia + 2 ib)/sqrt(3)`, `id = i_alpha cos + i_beta sin`, `iq = -i_alpha sin + i_beta cos`; the
encoder is aligned (theta_enc = rotor d-axis angle, `SensorParams.enc_offset = 0`).

## What is modelled

- PMSM in the rotor frame with Ld = Lq (saliency terms are in the equations), viscous plus tanh-smoothed Coulomb friction, load torque.
- Averaged inverter: leg voltage = duty * vdc; the motor sees leg minus common mode, so min-max injection does not change currents. Duties are held for the 50 us sample (ZOH); no dead time, no PWM ripple, no current sampling delay beyond the one-sample ZOH.
- Sensors: currents sampled at the start of the sample, rounded to float32, optionally noisy; encoder quantised to 4096 counts per mechanical revolution (16384 per electrical turn).
- Winding fault as an additive dq voltage pulse (`env` v_dist) for the trip scenario.

Not modelled: switching/PWM, dead time, inverter or sensor delay, iron losses, saturation, temperature,
encoder noise, DC-bus dynamics (ideal source), regeneration into the bus.

## Assumptions the controller must meet (scenario checks)

- Trip level `I_TRIP = 12 A` on |(id, iq)| (`params.py`); q-current limit `I_Q_MAX = 8 A`; speeds up to +-250 rad/s; no-load speed at 24 V is about 495 rad/s.
- Current sensor full scale +-40 A; `ia`, `ib` never exceed it in scenarios (the trip spike peaks near 12 A with the float reference).
- Start-up: closed_loop = 0 at t = 0 with `w_ref` = 100 rad/s from a standstill, rotor aligned with the controller's initial angle 0; encoder takes over at 0.1 s. Speed must be within 5 rad/s by 0.2 s with no reverse kick below -10 rad/s, and |id| <= 0.7 A.
- `w_ref` steps are 100 to 250 rad/s and 150 to -100 rad/s; the checks assume the controller rate-limits `w_ref` (reference uses 3000 rad/s^2) and settles within 50 ms (5 rad/s).
- Load step 0.12 N m (about 2.9 A iq); allowed dip 30 rad/s, recovery in 0.1 s (the reference dips 28 rad/s; loosen `T["load_dip"]` or tune the speed loop if the designed gains differ).
- Trip: a 0.5 ms, 30 V q-axis voltage spike at 0.1 s must set `fault` within 1.5 ms; from the step after the trip until enable falls duties are exactly 0.5; fault stays 1 after the spike is gone; enable low at 0.2-0.22 s clears it and duties are 0.5 while low; speed recovers by 0.37 s.
- Enable low: duties exactly 0.5 from the step after `enable` falls (the checks skip the first 0.1-0.2 ms) and no fault.
- DC-bus sag 24 to 16 V over 20 ms (0.05 N m load, w_ref 200): speed within 8 rad/s during the sag, 5 rad/s after recovery; no fault.
- `fault` and duties are only checked at 50 us granularity; outputs `id`, `iq` are not checked against truth in the scenarios.
