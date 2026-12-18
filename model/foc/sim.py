#!/usr/bin/env python3
"""FOC closed-loop harness: Python PMSM + inverter plant around a controller (see foc_ctrl_io.h).

The controller is `ref` (float64 reference, ref_float_ctrl.py), `py` (float32 Python model of the X2C
diagram, mbd/foc/design/foc_ctrl.py), or a shared library (`mbd`, `hand`, or a path to a .so).
Build libraries with `make lib IMPL=mbd|hand` in this directory.

    python3 sim.py --list
    python3 sim.py startup --ctrl ref            # summary + PASS/FAIL, exit code 0 iff all checks pass
    python3 sim.py all --ctrl mbd
    python3 sim.py all --compare py,mbd --tol 0  # lock-step, bit-exact (float32 bit patterns, ints exactly)
    python3 sim.py load_step --plot | --save-plots out/foc | --log run.npz
"""
import argparse
import ctypes
import os
import struct
import sys
import time

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(REPO, "mbd", "foc", "design"))

from params import MotorParams, SensorParams, TS         # noqa: E402
from pmsm import Pmsm, DcBus                             # noqa: E402
from sensors import Sensors                              # noqa: E402
import scenarios                                         # noqa: E402

F32_IN = ["ia", "ib", "vdc", "w_ref"]
IN_NAMES = F32_IN + ["theta_enc", "enable", "closed_loop"]
F32_OUT = ["duty_a", "duty_b", "duty_c", "id", "iq", "w_est"]
OUT_NAMES = F32_OUT + ["fault"]
INT_OUT = {"fault"}
LIBS = {m: os.path.join(HERE, "build", f"libfoc_ctrl_{m}.so") for m in ("mbd", "hand")}


class _In(ctypes.Structure):          # mirrors foc_ctrl_in_t
    _fields_ = [("ia", ctypes.c_float), ("ib", ctypes.c_float), ("vdc", ctypes.c_float),
                ("w_ref", ctypes.c_float), ("theta_enc", ctypes.c_int32),
                ("enable", ctypes.c_uint8), ("closed_loop", ctypes.c_uint8)]


class _Out(ctypes.Structure):         # mirrors foc_ctrl_out_t
    _fields_ = [("duty_a", ctypes.c_float), ("duty_b", ctypes.c_float), ("duty_c", ctypes.c_float),
                ("id", ctypes.c_float), ("iq", ctypes.c_float), ("w_est", ctypes.c_float),
                ("fault", ctypes.c_uint8)]


class CController:
    """Shared library exporting foc_ctrl_init / foc_ctrl_step."""

    def __init__(self, path, name=None):
        if not os.path.exists(path):
            sys.exit(f"{path} not found: run `make lib IMPL=...` in {HERE}")
        self.name = name or os.path.basename(path)
        self.lib = ctypes.CDLL(os.path.abspath(path))
        self.lib.foc_ctrl_init.restype = None
        self.lib.foc_ctrl_step.argtypes = [ctypes.POINTER(_In), ctypes.POINTER(_Out)]
        self.lib.foc_ctrl_step.restype = None
        n_in, n_out = self.lib.foc_ctrl_n_inputs(), self.lib.foc_ctrl_n_outputs()
        if (n_in, n_out) != (len(IN_NAMES), len(OUT_NAMES)):
            sys.exit(f"{path}: interface mismatch ({n_in},{n_out}) vs ({len(IN_NAMES)},{len(OUT_NAMES)})")
        self.i, self.o = _In(), _Out()

    def init(self):
        self.lib.foc_ctrl_init()

    def step(self, u):
        for n in IN_NAMES:
            setattr(self.i, n, u[n])
        self.lib.foc_ctrl_step(ctypes.byref(self.i), ctypes.byref(self.o))
        return {n: getattr(self.o, n) for n in OUT_NAMES}


def make_controller(spec):
    if spec == "ref":
        import ref_float_ctrl
        return ref_float_ctrl.make()
    if spec == "py":
        try:
            import foc_ctrl
        except ImportError:
            sys.exit("--ctrl py needs mbd/foc/design/foc_ctrl.py (make_py_controller)")
        c = foc_ctrl.make_py_controller()
        c.name = "py"
        return c
    if spec in LIBS:
        return CController(LIBS[spec], spec)
    return CController(spec)


def _f32bits(x):
    return struct.unpack("<I", struct.pack("<f", float(x)))[0]


class Compare:
    """Lock-step comparison; tol == 0 means bit-exact (float32 bit patterns, ints exactly)."""

    def __init__(self, names, tol):
        self.names, self.tol = names, tol
        self.first = None          # (step, field, a, b)
        self.max_diff = 0.0
        self.n_mismatch = 0

    def update(self, k, outs):
        a = outs[0]
        for j, o in enumerate(outs[1:], 1):
            for nm in OUT_NAMES:
                x, y = a[nm], o[nm]
                d = abs(float(x) - float(y))
                if np.isnan(d):
                    d = 0.0 if (np.isnan(float(x)) and np.isnan(float(y))) else np.inf
                bad = (nm in INT_OUT and int(x) != int(y)) or (
                    self.tol == 0 and nm not in INT_OUT and _f32bits(x) != _f32bits(y)) or (self.tol > 0 and d > self.tol)
                self.max_diff = max(self.max_diff, d)
                if bad:
                    self.n_mismatch += 1
                    if self.first is None:
                        self.first = (k, nm, x, y, f"{self.names[0]} vs {self.names[j]}")


def run(sc, ctrls, motor=None, sp=None, seed=0, cmp=None, safe_state="gate_off"):
    """Run scenario `sc`; the first controller drives the plant, the others see identical inputs.

    Driver layer: gates_on = enable && !fault, with `fault` the controller's previous-step output (one-sample
    hardware path: the enable line / over-current comparator reaches the PWM fault input the sample after
    the controller latched it). safe_state "gate_off": gates off means all six switches open (diode
    bridge, see Pmsm.step_gate_off); "asc": the duties are applied as-is (the controller's 1/2 = active
    short circuit)."""
    P = motor or MotorParams()
    plant = Pmsm(P)
    sens = Sensors(plant, sp, seed=seed)
    bus = DcBus(P.vdc, sc.bus)
    for c in ctrls:
        c.init()
    n = int(round(sc.duration / TS))
    keys = ["t", "gates_on"] + scenarios.TRUTH_KEYS + IN_NAMES + OUT_NAMES
    log = {k: np.zeros(n) for k in keys}
    duty = (0.5, 0.5, 0.5)
    prev_fault = 0
    t0 = time.time()
    for k in range(n):
        t = k * TS
        vdc_t = bus.v(t)
        u = sens.measure(vdc_t)
        cmd = sc.commands(t)
        u.update(w_ref=float(np.float32(cmd["w_ref"])), enable=int(cmd["enable"]), closed_loop=int(cmd["closed_loop"]))
        env = sc.env(t)
        TL, v_dist = env.get("TL", 0.0), env.get("v_dist", (0.0, 0.0))
        outs = [c.step(u) for c in ctrls]
        if cmp:
            cmp.update(k, outs)
        y = outs[0]
        ia, ib, ic = plant.phase_currents()
        log["t"][k] = t
        log["w"][k], log["id_t"][k], log["iq_t"][k] = plant.x[2], plant.x[0], plant.x[1]
        log["theta_e"][k], log["Te"][k], log["vdc_t"][k], log["TL"][k] = plant.theta_e, plant.torque(), vdc_t, TL
        log["i_mag"][k] = max(abs(ia), abs(ib), abs(ic))
        for nm in IN_NAMES:
            log[nm][k] = u[nm]
        for nm in OUT_NAMES:
            log[nm][k] = y[nm]
        duty = (y["duty_a"], y["duty_b"], y["duty_c"])
        gates_on = bool(int(cmd["enable"]) and not prev_fault) or safe_state == "asc"
        log["gates_on"][k] = gates_on
        prev_fault = int(y["fault"])
        if gates_on:
            plant.step(duty, vdc_t, TL, v_dist)
        else:
            plant.step_gate_off(vdc_t, TL)
        if not np.all(np.isfinite(plant.x)):
            print(f"  plant diverged at t={t:.4f}s")
            for key in log:
                log[key] = log[key][:k + 1]
            break
    log["wall_s"] = time.time() - t0
    return log


def _spans(t, mask):
    """[(t0, t1), ...] where mask is true."""
    m = np.asarray(mask, dtype=bool)
    edges = np.flatnonzero(np.diff(np.concatenate(([0], m.astype(np.int8), [0]))))
    dt = t[1] - t[0] if len(t) > 1 else 0.0
    return [(t[i], t[min(j, len(t) - 1)] + (dt if j >= len(t) else 0.0)) for i, j in zip(edges[::2], edges[1::2])]


def plot(sc, log, show=True, save=None):
    """One 4x2 dashboard per scenario. Shading: red = fault latched, grey = enable low,
    yellow = open-loop angle (closed_loop = 0), blue = gates off."""
    import matplotlib.pyplot as plt
    from matplotlib.patches import Patch
    from params import I_TRIP, I_Q_MAX
    t = log["t"]
    fig, ax = plt.subplots(4, 2, figsize=(14, 10.5), sharex=True)
    fig.canvas.manager.set_window_title(f"foc: {sc.name}") if fig.canvas.manager else None
    fig.suptitle(f"{sc.name} ({log.get('ctrl', '')})\n{sc.doc}", fontsize=10)
    shade = [(np.asarray(log["closed_loop"]) == 0, "gold", 0.15, "open loop"),
             (np.asarray(log["enable"]) == 0, "grey", 0.25, "enable low"),
             (np.asarray(log["fault"]) != 0, "red", 0.15, "fault latched"),
             (np.asarray(log["gates_on"]) == 0, "tab:blue", 0.12, "gates off")]
    for a in ax.flat:
        a.grid(True, alpha=0.3)
        for mask, color, alpha, _ in shade:
            for t0, t1 in _spans(t, mask):
                a.axvspan(t0, t1, color=color, alpha=alpha, lw=0)

    def panel(a, title, unit):
        a.set_title(title, fontsize=9, loc="left")
        a.set_ylabel(unit)
        a.legend(fontsize=7, loc="best")

    a = ax[0, 0]
    a.plot(t, log["w_ref"], "k--", lw=1, label="w_ref")
    a.plot(t, log["w"], lw=1.5, label="w (truth)")
    a.plot(t, log["w_est"], ":", lw=1.5, label="w_est (ctrl)")
    panel(a, "Mechanical speed", "rad/s")
    a = ax[0, 1]
    a.plot(t, log["id_t"], lw=1.2, label="id (truth)")
    a.plot(t, log["iq_t"], lw=1.2, label="iq (truth)")
    a.plot(t, log["id"], ":", label="id (ctrl)")
    a.plot(t, log["iq"], ":", label="iq (ctrl)")
    for y in (I_Q_MAX, -I_Q_MAX):
        a.axhline(y, color="tab:orange", lw=0.8, ls="--", alpha=0.6)
    panel(a, f"dq currents (dashed: iq limit ±{I_Q_MAX:g} A)", "A")
    a = ax[1, 0]
    a.plot(t, log["ia"], lw=1, label="ia")
    a.plot(t, log["ib"], lw=1, label="ib")
    panel(a, "Measured phase currents", "A")
    a = ax[1, 1]
    for k in ("duty_a", "duty_b", "duty_c"):
        a.plot(t, log[k], lw=0.8, label=k)
    a.set_ylim(-0.02, 1.02)
    panel(a, "PWM duties (0.5 = zero voltage)", "duty")
    a = ax[2, 0]
    a.plot(t, log["Te"], lw=1.2, label="Te")
    a.plot(t, log["TL"], "k--", lw=1, label="TL (load)")
    panel(a, "Torque", "N m")
    a = ax[2, 1]
    a.plot(t, log["vdc"], lw=1.5, label="vdc")
    lo, hi = float(np.min(log["vdc"])), float(np.max(log["vdc"]))
    a.set_ylim(min(lo, 24.0) - 2.0, max(hi, 24.0) + 2.0)
    panel(a, "DC bus", "V")
    a = ax[3, 0]
    a.step(t, log["enable"] + 2.4, where="post", label="enable")
    a.step(t, log["closed_loop"] + 1.2, where="post", label="closed_loop")
    a.step(t, log["fault"], where="post", color="red", label="fault")
    a.set_yticks([0.5, 1.7, 2.9], ["fault", "closed_loop", "enable"], fontsize=7)
    a.set_title("Mode flags (each lane 0/1)", fontsize=9, loc="left")
    a.set_xlabel("t (s)")
    a = ax[3, 1]
    a.plot(t, log["i_mag"], lw=1.2, label="max |phase i|")
    a.axhline(I_TRIP, color="red", ls="--", lw=1, label=f"trip {I_TRIP:g} A")
    panel(a, "Current magnitude", "A")
    a.set_xlabel("t (s)")
    fig.legend(handles=[Patch(color=c, alpha=al, label=l) for _, c, al, l in shade],
               loc="upper right", fontsize=8, ncol=4, frameon=False)
    fig.tight_layout(rect=(0, 0, 1, 0.95))
    if save:
        fig.savefig(save + ".png", dpi=100)
    if not show:
        plt.close(fig)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("scenario", nargs="?", default="startup", help="scenario name, or 'all'")
    ap.add_argument("--ctrl", default="ref", help="ref | py | mbd | hand | path/to/lib.so  (default ref)")
    ap.add_argument("--compare", help="comma list of controllers to run in lock-step, e.g. py,mbd")
    ap.add_argument("--list", action="store_true", help="list scenarios")
    ap.add_argument("--plot", action="store_true", help="show plots")
    ap.add_argument("--save-plots", metavar="PREFIX", help="write PNGs (headless-friendly)")
    ap.add_argument("--duration", type=float, help="override scenario duration (s)")
    ap.add_argument("--noise", type=float, default=0.0, help="rms current-sensor noise [A]")
    ap.add_argument("--safe-state", choices=("gate_off", "asc"), default="gate_off",
                    help="plant behaviour while enable is low or fault latched: gate_off = diode bridge "
                         "(coasting), asc = controller duties (1/2) applied as an active short circuit")
    ap.add_argument("--seed", type=int, default=0)
    ap.add_argument("--log", help="save log to .npz or .csv")
    ap.add_argument("--tol", type=float, default=1e-4, help="--compare: max allowed output difference (0 = bit-exact)")
    a = ap.parse_args(argv)

    if a.list:
        for s in scenarios.SCENARIOS.values():
            print(f"  {s.name:17s} {s.duration:5.2f}s  {s.doc}")
        return 0
    names = list(scenarios.SCENARIOS) if a.scenario == "all" else [a.scenario]
    specs = a.compare.split(",") if a.compare else [a.ctrl]
    ctrls = [make_controller(s) for s in specs]
    sp = SensorParams(i_noise=a.noise)
    all_ok = True
    for name in names:
        sc = scenarios.get(name)
        if a.duration:
            sc.duration = a.duration
        cmp = Compare(specs, a.tol) if a.compare else None
        log = run(sc, ctrls, sp=sp, seed=a.seed, cmp=cmp, safe_state=sc.safe_state or a.safe_state)
        results = sc.check(log)
        if cmp:
            what = "bit-exact" if a.tol == 0 else f"within {a.tol:g}"
            ok = cmp.n_mismatch == 0
            msg = f"{'/'.join(specs)} outputs {what} (max diff {cmp.max_diff:.3g})"
            if not ok:
                k, nm, x, y, who = cmp.first
                msg += f"; {cmp.n_mismatch} mismatches, first at step {k} (t={k * TS:.6f}s) field {nm}: {who} = {x!r} vs {y!r}"
            results.append((msg, ok))
        ok = all(r[1] for r in results)
        all_ok &= ok
        print(f"[{'PASS' if ok else 'FAIL'}] {name} ({ctrls[0].name}, {log['t'][-1]:.2f}s sim in {log['wall_s']:.1f}s)")
        for text, passed in results:
            print(f"    {'ok  ' if passed else 'FAIL'} {text}")
        if a.log:
            out = a.log if len(names) == 1 else a.log.replace(".", f"_{name}.", 1)
            arrs = {k: v for k, v in log.items() if isinstance(v, np.ndarray)}
            if out.endswith(".csv"):
                np.savetxt(out, np.column_stack(list(arrs.values())), delimiter=",", header=",".join(arrs), comments="")
            else:
                np.savez(out, **arrs)
        if a.plot or a.save_plots:
            log.setdefault("ctrl", ctrls[0].name)
            plot(sc, log, show=a.plot, save=a.save_plots and f"{a.save_plots}_{name}")
    if a.plot:
        import matplotlib.pyplot as plt
        plt.show()                                  # every scenario's window at once
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
