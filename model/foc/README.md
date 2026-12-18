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

## Scenarios

`sim.py all --save-plots figures/foc` regenerates the figures below (the X2C-generated controller,
`--ctrl mbd`; the Python model and the hand code give bit-identical controller outputs, so their
plots are the same). Each figure is one dashboard: speed, dq currents, measured phase currents, duties,
torque, DC bus, mode flags and current magnitude. Shading: gold = open-loop start-up angle, grey =
`enable` low, red = over-current fault latched. Dashed lines mark the ±8 A q-current limit and the 12 A trip.

A note on "off": with `enable` low or a fault latched, the controller holds every duty at ½. In this averaged
inverter model that is zero line-to-line voltage, i.e. the windings are actively shorted through the bridge,
so the back-EMF drives a braking current and the rotor stops within 15–30 ms instead of coasting. A real
drive would usually switch the gates off instead; that is a driver-layer decision outside the controller.

### startup

![startup](figures/foc_startup.png)

From standstill with `w_ref` = 100 rad/s and `closed_loop` = 0, the controller drives the motor from its own
integrated start-up angle (the rate-limited speed command times the pole pairs, wrapping through the Q31
range). The rotor follows the rotating field and the speed loop pulls it to 100 rad/s; at 0.1 s the angle
source switches to the encoder with only a small blip in `id`. Checks: within 5 rad/s from 0.2 s (worst
0.01), no reverse kick, |id| ≤ 0.7 A, peak current 2.1 A.

### speed_steps

![speed_steps](figures/foc_speed_steps.png)

Closed loop throughout: 100 → 250 rad/s at 0.12 s, → 150 at 0.25 s, → −100 at 0.35 s. The command is
rate-limited to 3000 rad/s², so speed ramps and iq sits at a constant acceleration current during each
ramp, with a small overshoot when the ramp ends. Reversing through zero shows the angle wrapping the other
way. Each plateau settles within 5 rad/s (worst 0.32).

### load_step

![load_step](figures/foc_load_step.png)

At 200 rad/s a 0.12 N·m load is applied at 0.15 s and removed at 0.3 s. The speed dips 21 rad/s (limit
30) and recovers in about 20 ms, while iq rises to about 3 A to carry the load. Removing the load gives
the mirror-image overshoot.

### overcurrent_trip

![overcurrent_trip](figures/foc_overcurrent_trip.png)

A 0.5 ms, 30 V q-axis voltage spike at 0.1 s (a winding fault or driver glitch) drives the current past
the 12 A trip. `fault` latches 0.35 ms after the spike starts. Duties go to exactly ½ on the next step,
the shorted windings brake the rotor to a stop, and the latch holds after the spike is gone. Pulling
`enable` low at 0.2–0.22 s clears it, and the drive restarts and returns to 150 rad/s.

### dc_bus_sag

![dc_bus_sag](figures/foc_dc_bus_sag.png)

At 200 rad/s with a 0.05 N·m load, the bus sags from 24 V to 16 V over 20 ms and recovers at 0.3 s.
The speed trace doesn't move: the DC-bus compensation divides the voltage command by the measured `vdc/2`,
so the duty amplitude widens as the bus drops and the motor sees the same voltage. No fault; speed within
0.01 rad/s.

### enable_toggle

![enable_toggle](figures/foc_enable_toggle.png)

`enable` is low for the first 20 ms (duties ½, PIs held in reset), high until 0.15 s, low again until
0.2 s, then high. While it is low, the PIs reset and the rotor brakes to a stop through the shorted
windings (see the note above). After each re-enable, the drive starts from the reset state and
reaches 150 rad/s with the same transient as the first start.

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

Not modelled: gate-off (coasting) when disabled, switching/PWM, dead time, inverter or sensor delay, iron losses, saturation, temperature,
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
