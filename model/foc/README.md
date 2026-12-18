# model/foc

Closed-loop harness for a field-oriented PMSM controller, analogous to [`../uav`](../uav): a Python plant
(PMSM dq model, averaged three-phase inverter, DC bus, current sensors, incremental encoder) around a
controller that is the Python reference of the X2C diagram (`py`), the X2C-generated C (`mbd`, from
`../../mbd/foc`) or the hand-coded C (`hand`, from `../../hand-code/foc`), all behind `foc_ctrl_io.h`.
A float64 reference controller (`ref`) is included as a sanity check of the harness.

| file | content |
|---|---|
| `params.py` | motor (24 V, 4 pole pairs, Rs 0.3 ohm, L 0.5 mH, psi 7 mWb, J 2e-5, B 2e-5, Coulomb 2 mN m), sensors, trip/limit constants |
| `pmsm.py` | dq electrical and mechanical dynamics (RK4, 10 sub-steps per 50 us sample), Clarke/Park, averaged inverter, gate-off diode-bridge model (coasting), DC bus with sag profile |
| `sensors.py` | current sensors (float32, clip at +-40 A, optional noise), DC-bus measurement, encoder as Q31 electrical angle |
| `scenarios.py` | startup, speed_steps, load_step, overcurrent_trip, asc_trip, dc_bus_sag, enable_toggle with PASS/FAIL checks; thresholds in the `T` dict |
| `sim.py` | CLI: `--ctrl`, `--compare`, `--tol`, `--safe-state`, `--plot`, `--save-plots`, `--log`, `--list`, `--noise`, `--seed`, `--duration` |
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

A note on "off": with `enable` low or a fault latched, the controller holds every duty at ½. That alone is
not what a real drive does. If those duties were applied to an averaged inverter they are zero line-to-line
voltage, i.e. an active short circuit (ASC): the back-EMF drives a braking current and the rotor stops within
15-30 ms. Real drives instead kill the gates through a hardware path (enable line / over-current comparator
into the PWM peripheral's fault input). The harness therefore has a driver layer,
`gates_on = enable && !fault`, where `fault` is the controller's previous-step output: it is produced at
the end of a step and acts from the next sample (a one-sample hardware-path assumption). With the gates off
the plant is the diode bridge: each phase with current into the motor is clamped to 0 V by its low-side
diode, out of the motor to the bus voltage by the high-side diode, and a phase whose current has reached
zero floats (and stays at zero) until its terminal voltage would leave [0, vdc]. Winding currents decay in
about 0.15 ms (energy goes back into the bus, treated as an ideal source/sink), after which Te = 0 and the
rotor coasts on friction. `--safe-state gate_off` (default) selects this; `--safe-state asc` applies the
duties as-is (ASC); the `asc_trip` scenario always uses ASC so that behaviour stays covered. The coasting
checks of `overcurrent_trip` and `enable_toggle` assume `gate_off` and fail under `--safe-state asc`.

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

A 0.5 ms, 30 V q-axis voltage spike at 0.1 s (a winding fault or driver glitch) drives the current to a
13.9 A peak, past the 12 A trip, and the speed kicks up by about 10 rad/s. `fault` latches 0.35 ms after
the spike starts; the gates are on for that sample and off from the next one (blue shading), and the duties
are exactly ½ from there. The current is gone within a fraction of a millisecond (the diodes return the
inductive energy to the bus) and the rotor coasts on friction from 160 to 136 rad/s over the next 100 ms
(Te = 0, no phase current). Pulling `enable` low at 0.2-0.22 s clears the latch. Re-enabling at 0.22 s
happens on a rotor still turning at 131.6 rad/s with the encoder angle, and the controller does a flying
restart: its speed-command ramp starts from the estimated speed (which tracked the encoder while the
gates were off) instead of from zero, so the speed error starts near zero. The speed never drops below the
coasting speed (dip 0.04 rad/s), peak current in the restart is 1.95 A (the old restart braked at the -8 A limit
down to 6 rad/s, peak 7.9 A), and the drive ramps up to 150 rad/s at the 3000 rad/s^2 ramp rate with a small
overshoot (within 0.03 rad/s by 0.37 s). The check requires a dip of at most 3 rad/s, a peak current below
4 A and a return to `w_ref`.

### asc_trip

![asc_trip](figures/foc_asc_trip.png)

The same spike with `--safe-state asc` semantics, for comparison: with duties ½ applied as a short circuit
the spike current peaks at 18 A (the short circuit keeps the current flowing; speed kicks to 178 rad/s) and the
short-circuit braking stops the rotor 18 ms after the spike (|w| < 5 rad/s from 0.118 s). Only 0.2 s long; no re-enable.

### dc_bus_sag

![dc_bus_sag](figures/foc_dc_bus_sag.png)

At 200 rad/s with a 0.05 N·m load, the bus sags from 24 V to 16 V over 20 ms and recovers at 0.3 s.
The speed trace doesn't move: the DC-bus compensation divides the voltage command by the measured `vdc/2`,
so the duty amplitude widens as the bus drops and the motor sees the same voltage. No fault; speed within
0.01 rad/s.

### enable_toggle

![enable_toggle](figures/foc_enable_toggle.png)

`enable` is low for the first 20 ms (duties ½, gates off, rotor at rest, PIs held in reset), high until
0.15 s, low again until 0.2 s, then high. While it is low the gates are off: the current is zero and the
rotor coasts from 150 to 137.8 rad/s on friction alone. Re-enabling at 0.2 s happens on the spinning rotor
and is a flying restart (see overcurrent_trip): the ramp starts from the estimated speed, the speed does not
dip (0.05 rad/s below the 137.8 rad/s at re-enable), the peak current is 1.5 A (no fault), and the speed
reaches 150 rad/s within 0.03 rad/s by 0.36 s.

## Interface and units

`ia, ib` [A]; `vdc` [V]; `w_ref` mechanical [rad/s]; `theta_enc` electrical angle as Q31
(INT32_MIN..INT32_MAX = [-pi, pi)); `enable`, `closed_loop` 0/1. Outputs: duties in [0,1) (1/2 = zero
voltage), `id, iq` [A], `w_est` mechanical [rad/s], `fault` 0/1. Clarke/Park are amplitude invariant,
`i_beta = (ia + 2 ib)/sqrt(3)`, `id = i_alpha cos + i_beta sin`, `iq = -i_alpha sin + i_beta cos`; the
encoder is aligned (theta_enc = rotor d-axis angle, `SensorParams.enc_offset = 0`).

## What is modelled

- PMSM in the rotor frame with Ld = Lq (saliency terms are in the equations), viscous plus tanh-smoothed Coulomb friction, load torque.
- Driver layer: `gates_on = enable && !fault` (fault from the previous step), `--safe-state {gate_off,asc}`. Gates off: diode bridge in the abc frame with zero-crossing events (no current reverses through a diode, floating phases), ideal bus sink for regeneration (Ld = Lq assumed there; a winding fault `v_dist` is not applied).
- Averaged inverter (gates on): leg voltage = duty * vdc; the motor sees leg minus common mode, so min-max injection does not change currents. Duties are held for the 50 us sample (ZOH); no dead time, no PWM ripple, no current sampling delay beyond the one-sample ZOH.
- Sensors: currents sampled at the start of the sample, rounded to float32, optionally noisy; encoder quantised to 4096 counts per mechanical revolution (16384 per electrical turn).
- Winding fault as an additive dq voltage pulse (`env` v_dist) for the trip scenario.

Not modelled: switching/PWM, dead time, inverter or sensor delay, iron losses, saturation, temperature,
encoder noise, DC-bus dynamics (ideal source/sink: regenerated energy is not seen as a bus voltage rise), diode drops, gate-driver delay beyond the one sample.

## Assumptions the controller must meet (scenario checks)

- Trip level `I_TRIP = 12 A` on |(id, iq)| (`params.py`); q-current limit `I_Q_MAX = 8 A`; speeds up to +-250 rad/s; no-load speed at 24 V is about 495 rad/s.
- Current sensor full scale +-40 A; `ia`, `ib` never exceed it in scenarios (the trip spike peaks near 12 A with the float reference).
- Start-up: closed_loop = 0 at t = 0 with `w_ref` = 100 rad/s from a standstill, rotor aligned with the controller's initial angle 0; encoder takes over at 0.1 s. Speed must be within 5 rad/s by 0.2 s with no reverse kick below -10 rad/s, and |id| <= 0.7 A.
- `w_ref` steps are 100 to 250 rad/s and 150 to -100 rad/s; the checks assume the controller rate-limits `w_ref` (reference uses 3000 rad/s^2) and settles within 50 ms (5 rad/s).
- Load step 0.12 N m (about 2.9 A iq); allowed dip 30 rad/s, recovery in 0.1 s (the reference dips 28 rad/s; loosen `T["load_dip"]` or tune the speed loop if the designed gains differ).
- Trip: a 0.5 ms, 30 V q-axis voltage spike at 0.1 s must set `fault` within 1.5 ms; from the step after the trip until enable falls duties are exactly 0.5 (and the harness gates are off); fault stays 1 after the spike is gone while the rotor coasts (>= 120 rad/s at 0.2 s); enable low at 0.2-0.22 s clears it and duties are 0.5 while low; the flying restart on the spinning rotor has a speed dip of at most 3 rad/s, stays below 4 A and speed recovers by 0.37 s.
- Enable low: duties exactly 0.5 from the step after `enable` falls (the checks skip the first 0.1-0.2 ms), no fault, and the re-enable on the coasting rotor is a flying restart (dip <= 3 rad/s, |i| < 4 A) and reaches 150 rad/s.
- DC-bus sag 24 to 16 V over 20 ms (0.05 N m load, w_ref 200): speed within 8 rad/s during the sag, 5 rad/s after recovery; no fault.
- `fault` and duties are only checked at 50 us granularity; outputs `id`, `iq` are not checked against truth in the scenarios.
