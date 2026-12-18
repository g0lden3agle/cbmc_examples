"""Scenarios for sim.py: commands, disturbances and PASS/FAIL checks.

Thresholds live in the `T` dict at the top so they can be tuned once the real controller exists.
Scenario time functions return plain dicts:
  commands(t) -> enable, closed_loop, w_ref [rad/s]     (controller inputs)
  env(t)      -> TL [N m], v_dist (vd, vq) [V]          (plant disturbances; bus via `bus`)
"""
from dataclasses import dataclass, field
from typing import Callable, Optional

import numpy as np

from params import I_TRIP

TRUTH_KEYS = ["w", "id_t", "iq_t", "theta_e", "Te", "vdc_t", "TL", "i_mag"]

T = dict(
    speed_tol=5.0,        # rad/s, settled speed error
    speed_tol_loose=8.0,  # rad/s, under sag / after re-enable
    load_dip=30.0,        # rad/s, max speed dip on the load step
    trip_latency=1.5e-3,  # s, from disturbance to fault flag
    restart_dip=3.0,      # rad/s, max speed drop below the coasting speed after a flying restart
    restart_i=4.0,        # A, max |i| after a flying restart (trip level is 12 A)
    max_i=40.0,           # A, plant phase current should never reach the sensor clip
    id_tol=0.7,           # A, |id| in steady state (id_ref = 0)
)


@dataclass
class Scenario:
    name: str
    doc: str
    duration: float
    commands: Callable
    env: Callable = lambda t: {}
    bus: Optional[list] = None
    checks: list = field(default_factory=list)
    safe_state: Optional[str] = None     # force the plant's safe state (None = take the --safe-state option)

    def check(self, log):
        return [c(log) for c in self.checks]


# ------------------------------------------------------------------------------------- check helpers
def _win(log, t0, t1):
    return (log["t"] >= t0) & (log["t"] < t1)


def settled(sig, ref, t0, t1, tol, unit=" rad/s"):
    def c(log):
        m = _win(log, t0, t1)
        worst = float(np.max(np.abs(log[sig][m] - ref))) if m.any() else np.inf
        return (f"|{sig} - {ref:g}| <= {tol:g}{unit} over [{t0:g},{t1:g}] s (worst {worst:.2f})", worst <= tol)
    return c


def duties_in_range(log):
    d = np.column_stack([log["duty_a"], log["duty_b"], log["duty_c"]])
    ok = bool(np.all(np.isfinite(d)) and np.all(d >= 0.0) and np.all(d < 1.0))
    return ("duties finite and in [0, 1)", ok)


def no_fault(log):
    return ("fault never set", not np.any(log["fault"] > 0))


def peak_below(sig, lim, unit=""):
    def c(log):
        p = float(np.max(np.abs(log[sig])))
        return (f"max |{sig}| <= {lim:g}{unit} (peak {p:.2f})", p <= lim)
    return c


def idle_duties(t0, t1, what):
    """All duties exactly 1/2 in [t0, t1) (zero voltage)."""
    def c(log):
        m = _win(log, t0, t1)
        d = np.column_stack([log["duty_a"], log["duty_b"], log["duty_c"]])[m]
        ok = bool(m.any() and np.all(d == 0.5))
        return (f"duties == 1/2 in [{t0:g},{t1:g}] s ({what})", ok)
    return c


def coasting(t0, t1, w0, what, w_min_frac=0.8):
    """Gates off in [t0, t1): winding current zero (after 0.5 ms), Te == 0, speed only lost to friction."""
    def c(log):
        m = _win(log, t0 + 5e-4, t1)
        gate_off = bool(np.all(log["gates_on"][_win(log, t0 + 1e-4, t1)] == 0))
        i_pk, te_pk = float(np.abs(log["i_mag"][m]).max()), float(np.abs(log["Te"][m]).max())
        k1 = int(np.searchsorted(log["t"], t1)) - 1
        w1 = float(log["w"][k1])
        mono = bool(np.all(np.diff(log["w"][_win(log, t0 + 5e-4, t1)]) <= 1e-9))
        ok = gate_off and i_pk < 1e-6 and te_pk < 1e-9 and mono and w_min_frac * w0 <= w1 < w0 + 15.0
        return (f"coasting in [{t0:g},{t1:g}] s ({what}): gates off, |i| {i_pk:.1e} A, |Te| {te_pk:.1e} N m, "
                f"speed decays only by friction to {w1:.1f} rad/s (>= {w_min_frac * w0:.0f})", ok)
    return c


def flag(sig, val, t0, t1, what):
    def c(log):
        m = _win(log, t0, t1)
        ok = bool(m.any() and np.all(log[sig][m] == val))
        return (f"{sig} == {val:g} in [{t0:g},{t1:g}] s ({what})", ok)
    return c


# ------------------------------------------------------------------------------------- scenarios
def _startup():
    def cmd(t):
        return dict(enable=1, closed_loop=int(t >= 0.1), w_ref=100.0)
    return Scenario(
        "startup", "open-loop angle ramp for 0.1 s, then hand over to the encoder (w_ref 100 rad/s)", 0.3, cmd,
        checks=[settled("w", 100.0, 0.2, 0.3, T["speed_tol"]),
                lambda lg: ("speed never below -10 rad/s (no reverse kick)", float(lg["w"].min()) > -10.0),
                settled("id_t", 0.0, 0.2, 0.3, T["id_tol"], " A"),
                no_fault, duties_in_range, peak_below("i_mag", I_TRIP, " A")])


def _speed_steps():
    prof = [(0.0, 100.0), (0.12, 250.0), (0.25, 150.0), (0.35, -100.0)]

    def cmd(t):
        w = [v for t0, v in prof if t >= t0][-1]
        return dict(enable=1, closed_loop=1, w_ref=w)
    return Scenario(
        "speed_steps", "closed-loop speed steps 100 -> 250 (0.12 s) -> 150 (0.25 s) -> -100 rad/s (0.35 s)", 0.5, cmd,
        checks=[settled("w", 100.0, 0.10, 0.12, T["speed_tol"]), settled("w", 250.0, 0.20, 0.25, T["speed_tol"]),
                settled("w", 150.0, 0.32, 0.35, T["speed_tol"]), settled("w", -100.0, 0.47, 0.5, T["speed_tol"]),
                no_fault, duties_in_range, peak_below("i_mag", I_TRIP, " A")])


def _load_step():
    def cmd(t):
        return dict(enable=1, closed_loop=1, w_ref=200.0)

    def env(t):
        return dict(TL=0.12 if 0.15 <= t < 0.3 else 0.0)

    def dip(lg):
        m = _win(lg, 0.15, 0.3)
        d = float(200.0 - lg["w"][m].min())
        return (f"speed dip on 0.12 N m load step <= {T['load_dip']:g} rad/s (dip {d:.1f})", d <= T["load_dip"])
    return Scenario(
        "load_step", "w_ref 200 rad/s, 0.12 N m load torque applied at 0.15 s and removed at 0.3 s", 0.45, cmd, env,
        checks=[settled("w", 200.0, 0.10, 0.15, T["speed_tol"]), dip, settled("w", 200.0, 0.27, 0.30, T["speed_tol"]),
                settled("w", 200.0, 0.42, 0.45, T["speed_tol"]),
                lambda lg: ("iq carries the load (mean iq in [0.2,0.3] s within 2.5..3.5 A)",
                            2.5 < float(lg["iq_t"][_win(lg, 0.2, 0.3)].mean()) < 3.5),
                no_fault, duties_in_range])


def flying_restart(t_en, t_end, t_ok, w_ref, label):
    """Re-enable at t_en on the coasting rotor: speed never falls more than T['restart_dip'] below the speed at
    re-enable, the current stays below T['restart_i'] and the drive reaches w_ref by t_ok."""
    def c(log):
        k0 = int(np.searchsorted(log["t"], t_en))
        w0 = float(log["w"][k0])
        m = _win(log, t_en, t_end)
        w_min = float(log["w"][m].min())
        i_pk = float(log["i_mag"][m].max())
        ok = (w0 - w_min <= T["restart_dip"]) and i_pk < T["restart_i"] and abs(float(log["w"][_win(log, t_ok, t_end)].mean()) - w_ref) <= T["speed_tol"]
        return (f"flying restart {label}: speed {w0:.1f} rad/s at re-enable, dip {w0 - w_min:.2f} rad/s (<= {T['restart_dip']:g}), "
                f"peak |i| {i_pk:.2f} A (< {T['restart_i']:g}), at w_ref by {t_ok:g} s", ok)
    return c


def _overcurrent(asc=False):
    t_f, d_f, t_en0, t_en1 = 0.1, 0.5e-3, 0.2, 0.22
    dur = 0.2 if asc else 0.4

    def cmd(t):
        return dict(enable=0 if t_en0 <= t < t_en1 else 1, closed_loop=1, w_ref=150.0)

    def env(t):    # 0.5 ms 30 V voltage spike on the q axis (winding short / driver glitch)
        return dict(v_dist=(0.0, 30.0) if t_f <= t < t_f + d_f else (0.0, 0.0))

    def peak(lg):
        p = float(lg["i_mag"].max())
        return (f"true |i| stays below the sensor clip ({T['max_i']:g} A; peak {p:.1f})", p < T["max_i"])

    def latency(lg):
        m = lg["fault"] > 0
        t_trip = lg["t"][m][0] if m.any() else np.inf
        return (f"fault flag within {T['trip_latency'] * 1e3:g} ms of the spike (tripped at {(t_trip - t_f) * 1e3:.2f} ms)",
                0.0 <= t_trip - t_f <= T["trip_latency"])

    def hold(lg):
        m = lg["fault"] > 0
        if not m.any():
            return ("duties held at 1/2 while latched: no trip", False)
        k0 = int(np.argmax(m))
        sel = (lg["t"] >= lg["t"][k0 + 1]) & (lg["t"] < (dur if asc else t_en0))
        d = np.column_stack([lg["duty_a"], lg["duty_b"], lg["duty_c"]])[sel]
        return (f"duties == 1/2 from the step after the trip until {'the end' if asc else f'enable falls ({t_en0:g} s)'}",
                bool(np.all(d == 0.5)))

    def gate_timing(lg):    # gates must follow the controller's fault output by exactly one sample
        m = lg["fault"] > 0
        k0 = int(np.argmax(m)) if m.any() else -1
        ok = k0 > 0 and bool(lg["gates_on"][k0] == 1 and np.all(lg["gates_on"][k0 + 1:int(np.searchsorted(lg["t"], t_en0))] == 0))
        return ("gates stay on in the step where fault is first set, off from the next step until enable falls", ok)

    if asc:
        return Scenario(
            "asc_trip", "same spike at 0.1 s with --safe-state asc semantics: the duties 1/2 short the windings, the back-EMF brakes the rotor to a stop",
            dur, cmd, env, safe_state="asc",
            checks=[settled("w", 150.0, 0.08, 0.1, T["speed_tol"]), latency, peak, hold,
                    flag("fault", 1, 0.11, dur, "latched"),
                    lambda lg: ("ASC brakes the rotor to a stop (|w| < 5 rad/s in [0.17,0.2] s)",
                                float(np.abs(lg["w"][_win(lg, 0.17, dur)]).max()) < 5.0),
                    lambda lg: ("gates never switched off (duties applied as-is)", bool(np.all(lg["gates_on"] == 1))),
                    duties_in_range])
    return Scenario(
        "overcurrent_trip", "0.5 ms 30 V q-axis spike at 0.1 s trips the latch and the gates go off (rotor coasts); enable low at 0.2-0.22 s clears it and the drive flies back to speed on the spinning rotor",
        dur, cmd, env,
        checks=[settled("w", 150.0, 0.08, 0.1, T["speed_tol"]), latency, peak, hold, gate_timing,
                flag("fault", 1, 0.11, t_en0, "latched after the spike has gone"),
                coasting(t_f + d_f + 1e-3, t_en0, 150.0, "fault latched, gates off"),
                flag("fault", 0, t_en0 + 2e-4, t_en1, "cleared by enable low"),
                flag("fault", 0, t_en1 + 1e-3, 0.4, "stays clear after re-enable"),
                idle_duties(t_en0 + 2e-4, t_en1, "enable low"),
                coasting(t_en0 + 1e-4, t_en1, 130.0, "enable low, gates off"),
                flying_restart(t_en1, 0.4, 0.37, 150.0, "after the trip"),
                settled("w", 150.0, 0.37, 0.4, T["speed_tol"]), duties_in_range])


def _dc_sag():
    def cmd(t):
        return dict(enable=1, closed_loop=1, w_ref=200.0)

    def env(t):
        return dict(TL=0.05)
    return Scenario(
        "dc_bus_sag", "w_ref 200 rad/s, 0.05 N m load; DC bus 24 -> 16 V (0.1-0.12 s), back to 24 V at 0.3 s", 0.45, cmd, env,
        bus=[(0.0, 24.0), (0.1, 24.0), (0.12, 16.0), (0.3, 16.0), (0.32, 24.0), (1.0, 24.0)],
        checks=[settled("w", 200.0, 0.095, 0.1, T["speed_tol"]), settled("w", 200.0, 0.17, 0.3, T["speed_tol_loose"]),
                settled("w", 200.0, 0.40, 0.45, T["speed_tol"]),
                lambda lg: ("input vdc follows the sag (min 15.9..16.1 V)", 15.9 <= float(lg["vdc"].min()) <= 16.1),
                no_fault, duties_in_range])


def _enable_toggle():
    def cmd(t):
        return dict(enable=0 if 0.15 <= t < 0.2 or t < 0.02 else 1, closed_loop=1, w_ref=150.0)

    return Scenario(
        "enable_toggle", "enable low 0-0.02 s, high, low again 0.15-0.2 s (gates off, rotor coasts), high again on the spinning rotor; w_ref 150 rad/s", 0.4, cmd,
        checks=[idle_duties(1e-4, 0.02, "enable low at start"), settled("w", 150.0, 0.12, 0.15, T["speed_tol"]),
                idle_duties(0.1502, 0.2, "enable low"),
                coasting(0.15, 0.2, 130.0, "enable low"), flying_restart(0.2, 0.4, 0.36, 150.0, "at 0.2 s"),
                flag("fault", 0, 0.0, 0.4, "no fault"),
                settled("w", 150.0, 0.36, 0.4, T["speed_tol"]), duties_in_range])


SCENARIOS = {s.name: s for s in (f() for f in (_startup, _speed_steps, _load_step, _overcurrent, _dc_sag,
                                               _enable_toggle, lambda: _overcurrent(asc=True)))}


def get(name):
    if name not in SCENARIOS:
        raise SystemExit(f"unknown scenario {name!r}; try --list")
    return SCENARIOS[name]
