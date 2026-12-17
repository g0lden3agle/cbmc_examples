"""Chapter scenarios for sim.py: commands, path managers, and PASS/FAIL checks.

Each scenario mirrors a book design-project task:
  ch6_*   6.3  step commands on airspeed, altitude and course (incl. |chi_c| > 180 deg), true states
  ch8     8.5  "change the simulation to use the estimated state in the autopilot"
  ch10_*  10.2/10.3  straight-line and orbit following (Algorithms 5, 6)
  ch11_*  11.1/11.2  waypoint following (Algorithm 8) and fillets (Algorithm 9)
"""
from dataclasses import dataclass, field
from typing import Callable, Optional
import copy

import numpy as np

from path_manager import LineManager, FilletManager

DEG = np.pi / 180.0
TRUTH_KEYS = ["pn", "pe", "h", "Va", "alpha", "beta", "phi", "theta", "psi", "chi", "Vg", "p", "q", "r"]


@dataclass
class Scenario:
    name: str
    doc: str
    duration: float
    commands: Callable = lambda t: {}
    checks: list = field(default_factory=list)
    Va0: float = 25.0
    h0: float = 100.0
    psi0: float = 0.0
    manager: Optional[Callable] = None
    manager_truth: bool = False
    waypoints: Optional[list] = None
    orbit: Optional[tuple] = None
    wind: tuple = (0.0, 0.0, 0.0)
    gust: Optional[str] = None

    def check(self, log):
        return [c(log) for c in self.checks]


# ------------------------------------------------------------------------------------- check helpers
def _win(log, t0, t1):
    t = log["t"]
    return (t >= t0) & (t < t1)


def settled(sig, ref, t0, t1, tol, unit="", scale=1.0, wrap=False):
    def c(log):
        m = _win(log, t0, t1)
        if not m.any():
            return (f"{sig} vs {ref} in [{t0},{t1}]s: no data", False)
        r = log[ref][m] if isinstance(ref, str) else ref
        e = log[sig][m] - r
        if wrap:
            e = (e + np.pi) % (2 * np.pi) - np.pi
        worst = float(np.max(np.abs(e))) * scale
        rname = ref if isinstance(ref, str) else f"{ref * scale:g}{unit}"
        return (f"|{sig} - {rname}| <= {tol}{unit} over [{t0},{t1}]s (worst {worst:.2f}{unit})", worst <= tol)
    return c


def bounded(sig, lo, hi, unit="", scale=1.0, t0=0.0):
    def c(log):
        m = log["t"] >= t0
        v = log[sig][m] * scale
        ok = bool(v.min() >= lo - 1e-6 and v.max() <= hi + 1e-6)
        return (f"{sig} within [{lo}, {hi}]{unit} (got [{v.min():.2f}, {v.max():.2f}])", ok)
    return c


def rms_error(est, true, t0, tol, unit="", scale=1.0, wrap=False):
    def c(log):
        m = log["t"] >= t0
        e = log[est][m] - log[true][m]
        if wrap:
            e = (e + np.pi) % (2 * np.pi) - np.pi
        rms = float(np.sqrt(np.mean(e ** 2))) * scale
        return (f"RMS({est} - {true}) <= {tol}{unit} after {t0}s (got {rms:.2f}{unit})", rms <= tol)
    return c


def path_error(log, est=False):
    """Distance to the commanded path (line: horizontal cross-track; orbit: |d - rho|), from the true
    position or (est=True) from the controller's position estimate, which is what guidance sees."""
    pn, pe = (log["est_pn"], log["est_pe"]) if est else (log["pn"], log["pe"])
    line = (pe - log["path_r_e"]) * log["path_q_n"] - (pn - log["path_r_n"]) * log["path_q_e"]
    line = line / np.maximum(np.hypot(log["path_q_n"], log["path_q_e"]), 1e-9)
    orb = np.hypot(pn - log["path_c_n"], pe - log["path_c_e"]) - log["path_rho"]
    return np.where(log["path_type"] >= 0.5, orb, line)


def path_tracked(t0, tol, est=False):
    what = "estimated-position" if est else "true-position"
    def c(log):
        m = log["t"] >= t0
        worst = float(np.max(np.abs(path_error(log, est)[m])))
        return (f"{what} path error <= {tol} m after {t0}s (worst {worst:.1f} m)", worst <= tol)
    return c


def path_tracked_rms(t0, tol, est=False):
    what = "estimated-position" if est else "true-position"
    def c(log):
        m = log["t"] >= t0
        rms = float(np.sqrt(np.mean(path_error(log, est)[m] ** 2)))
        return (f"RMS {what} path error <= {tol} m after {t0}s (got {rms:.1f} m)", rms <= tol)
    return c


def reached_index(i_final):
    def c(log):
        got = int(log["wp_index"].max())
        return (f"path manager reached waypoint segment {i_final} (got {got})", got >= i_final)
    return c


def no_abort(duration):
    def c(log):
        return (f"flew the full {duration:.0f}s", log["t"][-1] >= duration - 0.02)
    return c


def steps(*pairs):
    """[(t_start, value), ...] -> piecewise-constant function of t."""
    def f(t):
        v = pairs[0][1]
        for ts, val in pairs:
            if t >= ts:
                v = val
        return v
    return f


# --------------------------------------------------------------------------------------- scenarios
def _ch6_lat():
    chi = steps((0, 0.0), (5, 90 * DEG), (35, -150 * DEG), (70, 3 * np.pi))   # last is 540 deg = 180 deg
    return Scenario(
        "ch6_lat", "course steps (incl. a 120 deg turn through +/-180 and a 540 deg command), true states",
        100.0, commands=lambda t: dict(mode_est=1.0, cmd_chi=chi(t)),
        checks=[no_abort(100), settled("chi", 90 * DEG, 25, 35, 2.0, " deg", 1 / DEG, wrap=True),
                settled("chi", -150 * DEG, 60, 70, 2.0, " deg", 1 / DEG, wrap=True),
                settled("chi", np.pi, 90, 100, 2.0, " deg", 1 / DEG, wrap=True),
                bounded("phi", -48, 48, " deg", 1 / DEG),
                settled("h", 100.0, 10, 100, 3.0, " m"),
                settled("beta", 0.0, 25, 35, 1.0, " deg", 1 / DEG)])


def _ch6_lon(tecs=False):
    h = steps((0, 100.0), (5, 130.0), (45, 90.0))
    Va = steps((0, 25.0), (85, 30.0), (115, 22.0))
    name = "ch6_tecs" if tecs else "ch6_lon"
    tol_h = 2.0 if tecs else 1.0
    return Scenario(
        name, ("TECS (6.2)" if tecs else "successive loop closure (6.1.2)") +
        ": altitude steps 100->130->90 m, airspeed 25->30->22 m/s, true states",
        150.0, commands=lambda t: dict(mode_est=1.0, mode_lon=1.0 if tecs else 0.0, cmd_h=h(t), cmd_Va=Va(t)),
        checks=[no_abort(150), settled("h", "cmd_h", 35, 45, tol_h, " m"),
                settled("h", "cmd_h", 75, 85, tol_h, " m"),
                settled("Va", "cmd_Va", 105, 115, 0.5, " m/s"),
                settled("Va", "cmd_Va", 140, 150, 0.5, " m/s"),
                settled("h", "cmd_h", 140, 150, tol_h, " m"),
                bounded("delta_t", 0, 1), bounded("theta", -31, 31, " deg", 1 / DEG),
                settled("chi", 0.0, 0, 150, 2.0, " deg", 1 / DEG, wrap=True)])


def _ch8():
    chi = steps((0, 0.0), (10, 90 * DEG), (45, -45 * DEG))
    h = steps((0, 100.0), (20, 120.0), (60, 100.0))
    return Scenario(
        "ch8", "autopilot on estimated states (8.3 LPF inversion + 8.8 attitude EKF), noisy sensors, 1 Hz GPS",
        100.0, commands=lambda t: dict(mode_est=0.0, cmd_chi=chi(t), cmd_h=h(t)),
        checks=[no_abort(100), rms_error("est_phi", "phi", 2, 2.0, " deg", 1 / DEG),
                rms_error("est_theta", "theta", 2, 2.0, " deg", 1 / DEG),
                rms_error("est_h", "h", 2, 1.0, " m"), rms_error("est_Va", "Va", 2, 0.5, " m/s"),
                rms_error("est_chi", "chi", 2, 8.0, " deg", 1 / DEG, wrap=True),
                settled("chi", 90 * DEG, 35, 45, 5.0, " deg", 1 / DEG, wrap=True),
                settled("chi", -45 * DEG, 80, 100, 5.0, " deg", 1 / DEG, wrap=True),
                settled("h", "cmd_h", 50, 60, 3.0, " m"), settled("h", "cmd_h", 90, 100, 3.0, " m")])


def _line(name, doc, q, r=(0.0, 200.0, -100.0), wind=(0, 0, 0), gust=None, est=True, tol=5.0):
    q = np.asarray(q, float) / np.linalg.norm(q)
    path = dict(mode_guide=1.0, mode_est=0.0 if est else 1.0, path_type=0.0,
                path_r_n=r[0], path_r_e=r[1], path_r_d=r[2], path_q_n=q[0], path_q_e=q[1], path_q_d=q[2])
    return Scenario(name, doc, 120.0, commands=lambda t: path, wind=wind, gust=gust,
                    waypoints=[r, np.asarray(r) + 2500 * q],
                    checks=[no_abort(120), path_tracked(60, tol, est=True), path_tracked_rms(60, tol / 2, est=True),
                            path_tracked(60, 15.0)])


def _orbit(name, doc, lam=1.0, wind=(0, 0, 0), gust=None, est=True, tol=6.0):
    c, rho = (300.0, 0.0, -120.0), 150.0
    path = dict(mode_guide=1.0, mode_est=0.0 if est else 1.0, path_type=1.0, path_c_n=c[0], path_c_e=c[1],
                path_c_d=c[2], path_rho=rho, path_lambda=lam)
    return Scenario(name, doc, 150.0, commands=lambda t: path, orbit=(c, rho), wind=wind, gust=gust,
                    checks=[no_abort(150), path_tracked(70, tol, est=True), path_tracked(70, 15.0),
                            settled("h", 120.0, 70, 150, 5.0 if gust else 3.0, " m")])


WAYPOINTS = [(0, 0, -100), (600, 0, -100), (600, 600, -120), (0, 600, -120), (0, 1200, -100)]


def _ch11(fillet):
    if fillet:
        return Scenario("ch11_fillet", "waypoints with R=120 m fillets (Algorithm 9), estimated states",
                        200.0, commands=lambda t: dict(mode_guide=1.0, mode_est=0.0),
                        manager=lambda: FilletManager(WAYPOINTS, 120.0), waypoints=WAYPOINTS,
                        checks=[no_abort(200), reached_index(4), path_tracked_rms(20, 8.0, est=True),
                                bounded("phi", -48, 48, " deg", 1 / DEG)])
    return Scenario("ch11_line", "waypoints with half-plane switching (Algorithm 8), estimated states",
                    200.0, commands=lambda t: dict(mode_guide=1.0, mode_est=0.0),
                    manager=lambda: LineManager(WAYPOINTS), waypoints=WAYPOINTS,
                    checks=[no_abort(200), reached_index(4), bounded("phi", -48, 48, " deg", 1 / DEG)])


SCENARIOS = {s.name: s for s in [
    _ch6_lat(), _ch6_lon(False), _ch6_lon(True), _ch8(),
    _line("ch10_line", "straight-line following (Alg. 5), start 200 m off the line, estimated states",
          (1.0, 1.0, 0.0)),
    _line("ch10_line_climb", "climbing straight line (q_d < 0), estimated states", (1.0, 0.3, -0.08)),
    _line("ch10_line_wind", "straight line with 6 m/s cross wind + light Dryden gusts",
          (1.0, 1.0, 0.0), wind=(0.0, -6.0, 0.0), gust="low_light", tol=8.0),
    _orbit("ch10_orbit", "orbit rho=150 m clockwise (Alg. 6) with roll feedforward, estimated states"),
    _orbit("ch10_orbit_ccw", "orbit rho=150 m counter-clockwise, estimated states", lam=-1.0),
    _orbit("ch10_orbit_wind", "orbit with 5 m/s wind + light gusts", wind=(3.0, 4.0, 0.0), gust="low_light",
           tol=12.0),
    _ch11(False), _ch11(True),
]}


def get(name):
    if name not in SCENARIOS:
        raise SystemExit(f"unknown scenario {name!r}; try --list")
    return copy.deepcopy(SCENARIOS[name])
