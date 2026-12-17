#!/usr/bin/env python3
"""UAV closed-loop harness: Python plant (Ch 3-5, 7, 11) around a controller (Ch 6, 8, 10).

The controller is either the Python float32 reference of the X2C block diagram (`--ctrl py`) or a
shared library implementing doc/uav/controller_interface.md (`--ctrl mbd`, `--ctrl hand`, or
`--ctrl path/to/lib.so`). Build the libraries with `make` in this directory.

    python3 sim.py --list                               # scenarios
    python3 sim.py ch6_lat                              # headless: summary + PASS/FAIL exit code
    python3 sim.py ch10_orbit --plot                    # time histories + ground track
    python3 sim.py ch11_fillet --animate                # 3-D animation (also --plot)
    python3 sim.py all --ctrl mbd                       # every scenario against generated C
    python3 sim.py ch8 --log out.npz                    # save the full log
    python3 sim.py ch6_lon --compare py,mbd             # lock-step two controllers, report max diff
"""
import argparse
import ctypes
import os
import sys
import time

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(REPO, "mbd", "uav", "design"))

from dynamics import Mav, make_state                     # noqa: E402
from params import P0                                    # noqa: E402
from sensors import Sensors, SensorParams                # noqa: E402
from wind import DrydenGust                              # noqa: E402
from tools import R_v_to_b_quat                          # noqa: E402
from aero import forces_moments                          # noqa: E402
from trim import compute_trim                            # noqa: E402
import uav_ctrl                                          # noqa: E402
import scenarios                                         # noqa: E402

IN_NAMES = [n for n, _, _ in uav_ctrl.INPUTS]
OUT_NAMES = [n for n, _, _ in uav_ctrl.OUTPUTS]
TS = uav_ctrl.TS
LIBS = {"mbd": os.path.join(HERE, "build", "libuav_ctrl_mbd.so"),
        "hand": os.path.join(HERE, "build", "libuav_ctrl_hand.so")}


# ------------------------------------------------------------------------------------- controllers
class PyController:
    """Float32 reference interpreter of the X2C block graph."""
    name = "py"

    def __init__(self):
        g, self.gains, self.design = uav_ctrl.build()
        self.runner = g.compile()
        x2c_c = os.path.join(REPO, "mbd", "uav", "generated", "X2C.c")
        if os.path.exists(x2c_c):            # use X2C's exact block order once code exists
            import x2c_order
            self.runner.use_order(x2c_order.order_from_x2c(x2c_c, g))
            self.runner.use_params(x2c_order.params_from_x2c(x2c_c))

    def init(self):
        self.runner.reset()

    def step(self, u):
        y = self.runner.step([u[n] for n in IN_NAMES])
        return dict(zip(OUT_NAMES, y.astype(float)))


class _In(ctypes.Structure):
    _fields_ = [(n, ctypes.c_float) for n in IN_NAMES]


class _Out(ctypes.Structure):
    _fields_ = [(n, ctypes.c_float) for n in OUT_NAMES]


class CController:
    """Any shared library exporting uav_ctrl_init / uav_ctrl_step (see uav_ctrl_io.h)."""

    def __init__(self, path, name=None):
        if not os.path.exists(path):
            sys.exit(f"{path} not found: run `make` in {HERE}")
        self.name = name or os.path.basename(path)
        self.lib = ctypes.CDLL(os.path.abspath(path))
        self.lib.uav_ctrl_init.restype = None
        self.lib.uav_ctrl_step.argtypes = [ctypes.POINTER(_In), ctypes.POINTER(_Out)]
        self.lib.uav_ctrl_step.restype = None
        n_in = self.lib.uav_ctrl_n_inputs()
        n_out = self.lib.uav_ctrl_n_outputs()
        if (n_in, n_out) != (len(IN_NAMES), len(OUT_NAMES)):
            sys.exit(f"{path}: interface mismatch ({n_in},{n_out}) vs ({len(IN_NAMES)},{len(OUT_NAMES)})")
        self.i, self.o = _In(), _Out()

    def init(self):
        self.lib.uav_ctrl_init()

    def step(self, u):
        for n in IN_NAMES:
            setattr(self.i, n, u[n])
        self.lib.uav_ctrl_step(ctypes.byref(self.i), ctypes.byref(self.o))
        return {n: float(getattr(self.o, n)) for n in OUT_NAMES}


def make_controller(spec):
    if spec == "py":
        return PyController()
    if spec in LIBS:
        return CController(LIBS[spec], spec)
    return CController(spec)


# --------------------------------------------------------------------------------------------- sim
def truth(mav, delta, wind_ned, gust_b):
    x = mav.x
    R_vb = R_v_to_b_quat(x[6:10])
    _, air = forces_moments(mav.P, x[3:6], x[10:13], R_vb, delta, wind_ned, gust_b)
    v_ned = R_vb.T @ x[3:6]
    phi, theta, psi = mav.euler()
    return dict(pn=x[0], pe=x[1], h=-x[2], Va=air["Va"], alpha=air["alpha"], beta=air["beta"],
                phi=phi, theta=theta, psi=psi, chi=np.arctan2(v_ned[1], v_ned[0]),
                Vg=np.hypot(v_ned[0], v_ned[1]), p=x[10], q=x[11], r=x[12])


def run(sc, ctrls, wind=(0, 0, 0), gust=None, seed=0, sensor_noise=True, quiet=False):
    """Run scenario `sc` with one or more controllers in lock-step (the first one flies)."""
    P = P0
    x_tr, d_tr, _ = compute_trim(P, sc.Va0)
    x0 = make_state(pn=0.0, pe=0.0, pd=-sc.h0, u=x_tr[3], v=x_tr[4], w=x_tr[5],
                    phi=0.0, theta=x_tr[7], psi=sc.psi0)
    mav = Mav(P, x0)
    sens = Sensors(P, SensorParams(noise=sensor_noise), seed=seed)
    dryden = DrydenGust(TS, sc.Va0, gust, seed=seed + 1) if gust else None
    mgr = sc.manager() if sc.manager else None
    for c in ctrls:
        c.init()
    delta = (d_tr[0], d_tr[1], d_tr[2], d_tr[3])
    n = int(round(sc.duration / TS))
    log = {k: np.zeros(n) for k in ["t"] + scenarios.TRUTH_KEYS + IN_NAMES + OUT_NAMES
           + ["wp_index", "max_diff"]}
    path = {k: 0.0 for k in IN_NAMES if k.startswith("path_")}
    path.update(path_q_n=1.0, path_rho=100.0, path_lambda=1.0)
    t0 = time.time()
    for k in range(n):
        t = k * TS
        gust_b = dryden.update() if dryden else np.zeros(3)
        tr = truth(mav, delta, wind, gust_b)
        u = dict(sens.measure(t, mav.x, delta, wind, gust_b))
        u.update({"true_" + key: tr[key] for key in
                  ("pn", "pe", "h", "Va", "phi", "theta", "chi", "p", "q", "r", "Vg")})
        u.update(mode_est=0.0, mode_guide=0.0, mode_lon=0.0, cmd_Va=sc.Va0, cmd_h=sc.h0, cmd_chi=sc.psi0)
        u.update(path)
        u.update(sc.commands(t))
        if mgr is not None:
            path.update(mgr.update(np.array([tr["pn"], tr["pe"], -tr["h"]]) if sc.manager_truth else
                                   np.array([prev["est_pn"], prev["est_pe"], -prev["est_h"]])
                                   if k else np.array([0.0, 0.0, -sc.h0])))
            u.update(path)
        outs = [c.step(u) for c in ctrls]
        y = outs[0]
        diff = 0.0
        for o in outs[1:]:
            diff = max(diff, max(abs(o[nm] - y[nm]) for nm in OUT_NAMES))
        prev = y
        delta = (y["delta_e"], y["delta_a"], y["delta_r"], y["delta_t"])
        log["t"][k] = t
        for key in scenarios.TRUTH_KEYS:
            log[key][k] = tr[key]
        for nm in IN_NAMES:
            log[nm][k] = u[nm]
        for nm in OUT_NAMES:
            log[nm][k] = y[nm]
        log["wp_index"][k] = getattr(mgr, "i", 0) if mgr else 0
        log["max_diff"][k] = diff
        mav.step(delta, TS, wind, gust_b)
        if not np.all(np.isfinite(mav.x)) or -mav.x[2] < -50:
            if not quiet:
                print(f"  aborted at t={t:.2f}s (state diverged / ground)")
            for key in log:
                log[key] = log[key][:k + 1]
            break
    log["wall_s"] = time.time() - t0
    return log


# -------------------------------------------------------------------------------------------- views
def plot(sc, log, show=True, save=None):
    import matplotlib.pyplot as plt
    deg = 180 / np.pi
    t = log["t"]
    fig, ax = plt.subplots(4, 2, figsize=(13, 10), sharex=True)
    fig.suptitle(f"{sc.name}: {sc.doc}")
    a = ax[0, 0]; a.plot(t, log["h"], label="h"); a.plot(t, log["ref_h"], "--", label="ref_h")
    a.plot(t, log["est_h"], ":", label="est_h"); a.set_ylabel("m"); a.legend(fontsize=8)
    a = ax[0, 1]; a.plot(t, log["Va"], label="Va"); a.plot(t, log["cmd_Va"], "--", label="cmd_Va")
    a.plot(t, log["est_Va"], ":", label="est_Va"); a.set_ylabel("m/s"); a.legend(fontsize=8)
    a = ax[1, 0]; a.plot(t, log["chi"] * deg, label="chi"); a.plot(t, log["ref_chi"] * deg, "--", label="ref_chi")
    a.plot(t, log["est_chi"] * deg, ":", label="est_chi"); a.set_ylabel("deg"); a.legend(fontsize=8)
    a = ax[1, 1]; a.plot(t, log["phi"] * deg, label="phi"); a.plot(t, log["ref_phi"] * deg, "--", label="ref_phi")
    a.plot(t, log["est_phi"] * deg, ":", label="est_phi"); a.set_ylabel("deg"); a.legend(fontsize=8)
    a = ax[2, 0]; a.plot(t, log["theta"] * deg, label="theta")
    a.plot(t, log["ref_theta"] * deg, "--", label="ref_theta"); a.plot(t, log["est_theta"] * deg, ":", label="est_theta")
    a.set_ylabel("deg"); a.legend(fontsize=8)
    a = ax[2, 1]; a.plot(t, log["beta"] * deg, label="beta"); a.plot(t, log["alpha"] * deg, label="alpha")
    a.set_ylabel("deg"); a.legend(fontsize=8)
    a = ax[3, 0]
    for k in ("delta_e", "delta_a", "delta_r"):
        a.plot(t, log[k] * deg, label=k)
    a.set_ylabel("deg"); a.set_xlabel("t (s)"); a.legend(fontsize=8)
    a = ax[3, 1]; a.plot(t, log["delta_t"], label="delta_t"); a.set_xlabel("t (s)"); a.legend(fontsize=8)
    fig.tight_layout()
    fig2, b = plt.subplots(figsize=(7, 7))
    b.plot(log["pe"], log["pn"], label="true")
    b.plot(log["est_pe"], log["est_pn"], ":", label="estimate")
    if sc.waypoints is not None:
        W = np.asarray(sc.waypoints)
        b.plot(W[:, 1], W[:, 0], "k--o", ms=4, label="waypoints")
    if sc.orbit is not None:
        c, rho = sc.orbit
        th = np.linspace(0, 2 * np.pi, 200)
        b.plot(c[1] + rho * np.sin(th), c[0] + rho * np.cos(th), "k--", label="orbit")
    b.set_aspect("equal"); b.set_xlabel("east (m)"); b.set_ylabel("north (m)"); b.legend(); b.set_title(sc.name)
    if save:
        fig.savefig(save + "_time.png", dpi=90)
        fig2.savefig(save + "_track.png", dpi=90)
    if show:
        plt.show()


def animate(sc, log, speed=4.0):
    import matplotlib.pyplot as plt
    from mpl_toolkits.mplot3d.art3d import Poly3DCollection
    from mav_viewer import make_polys
    fig = plt.figure(figsize=(9, 8))
    ax = fig.add_subplot(projection="3d")
    ax.plot(log["pe"], log["pn"], log["h"], "b-", lw=0.6, alpha=0.4)
    if sc.waypoints is not None:
        W = np.asarray(sc.waypoints)
        ax.plot(W[:, 1], W[:, 0], -W[:, 2], "k--o", ms=3)
    span = max(np.ptp(log["pn"]), np.ptp(log["pe"]), 100.0)
    mid = ((log["pe"].max() + log["pe"].min()) / 2, (log["pn"].max() + log["pn"].min()) / 2)
    ax.set_xlim(mid[0] - span / 2, mid[0] + span / 2)
    ax.set_ylim(mid[1] - span / 2, mid[1] + span / 2)
    ax.set_zlim(log["h"].min() - 20, log["h"].max() + 20)
    ax.set_xlabel("east"); ax.set_ylabel("north"); ax.set_zlabel("h")
    scale = span / 60.0
    coll = Poly3DCollection([], facecolor="tab:orange", edgecolor="k", lw=0.3)
    ax.add_collection3d(coll)
    title = ax.set_title("")
    step = max(1, int(speed * 0.05 / TS))
    for k in range(0, len(log["t"]), step):
        polys = make_polys(0, 0, 0, log["phi"][k], log["theta"][k], log["psi"][k])
        # make_polys returns (east, north, up) plot coordinates about the origin: scale and move
        offset = np.array([log["pe"][k], log["pn"][k], log["h"][k]])
        conv = [P * scale + offset for P in polys]
        coll.set_verts(conv)
        title.set_text(f"{sc.name}  t={log['t'][k]:.1f}s")
        plt.pause(0.001)
        if not plt.fignum_exists(fig.number):
            return
    plt.show()


# --------------------------------------------------------------------------------------------- main
def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("scenario", nargs="?", default="ch6_lat", help="scenario name, or 'all'")
    ap.add_argument("--ctrl", default="py", help="py | mbd | hand | path/to/lib.so  (default py)")
    ap.add_argument("--compare", help="comma list of controllers to run in lock-step, e.g. py,mbd")
    ap.add_argument("--list", action="store_true", help="list scenarios")
    ap.add_argument("--plot", action="store_true", help="show time-history and ground-track plots")
    ap.add_argument("--save-plots", metavar="PREFIX", help="write PNGs (headless-friendly)")
    ap.add_argument("--animate", action="store_true", help="3-D animation of the flight")
    ap.add_argument("--duration", type=float, help="override scenario duration (s)")
    ap.add_argument("--wind", type=float, nargs=3, metavar=("WN", "WE", "WD"), help="steady wind NED (m/s)")
    ap.add_argument("--gust", choices=["low_light", "low_moderate", "medium_light", "medium_moderate"])
    ap.add_argument("--no-noise", action="store_true", help="noise-free sensors")
    ap.add_argument("--seed", type=int, default=0)
    ap.add_argument("--log", help="save log to .npz or .csv")
    ap.add_argument("--tol", type=float, default=1e-4, help="--compare: max allowed output difference")
    a = ap.parse_args(argv)

    if a.list:
        for s in scenarios.SCENARIOS.values():
            print(f"  {s.name:14s} {s.duration:6.0f}s  {s.doc}")
        return 0
    names = list(scenarios.SCENARIOS) if a.scenario == "all" else [a.scenario]
    specs = a.compare.split(",") if a.compare else [a.ctrl]
    ctrls = [make_controller(s) for s in specs]
    all_ok = True
    for name in names:
        sc = scenarios.get(name)
        if a.duration:
            sc.duration = a.duration
        wind = tuple(a.wind) if a.wind else sc.wind
        log = run(sc, ctrls, wind=wind, gust=a.gust or sc.gust, seed=a.seed, sensor_noise=not a.no_noise)
        results = sc.check(log)
        if a.compare:
            md = float(np.max(log["max_diff"]))
            results.append((f"{'/'.join(specs)} outputs agree (max diff {md:.3g} <= {a.tol:g})", md <= a.tol))
        ok = all(r[1] for r in results)
        all_ok &= ok
        print(f"[{'PASS' if ok else 'FAIL'}] {name} ({ctrls[0].name}, {log['t'][-1]:.0f}s sim in {log['wall_s']:.1f}s)")
        for text, passed in results:
            print(f"    {'ok  ' if passed else 'FAIL'} {text}")
        if a.log:
            out = a.log if len(names) == 1 else a.log.replace(".", f"_{name}.", 1)
            if out.endswith(".csv"):
                keys = [k for k in log if isinstance(log[k], np.ndarray)]
                np.savetxt(out, np.column_stack([log[k] for k in keys]), delimiter=",",
                           header=",".join(keys), comments="")
            else:
                np.savez(out, **{k: v for k, v in log.items() if isinstance(v, np.ndarray)})
        if a.plot or a.save_plots:
            plot(sc, log, show=a.plot, save=a.save_plots and f"{a.save_plots}_{name}")
        if a.animate:
            animate(sc, log)
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
