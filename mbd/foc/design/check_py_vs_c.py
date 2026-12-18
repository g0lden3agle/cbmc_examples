#!/usr/bin/env python3
"""Lockstep check: the Python interpreter (foc_ctrl.PyController) against the generated C code.

    python3 check_py_vs_c.py [--steps 250000] [--seed 1] [--lib ../../../model/foc/build/libfoc_ctrl_mbd.so]

Both run on the same inputs (random walks that excite the PIs and the latch, per-field edge values,
INT32_MIN/MAX angles, +-0.0f, subnormals, huge finite floats, enable/closed_loop toggles). Every output
must be bit-equal; float outputs are compared by bit pattern. Exit status 1 on the first mismatch.

A small fraction of inputs is *outside* the documented contract (|IN*SCALE| >= 2^63, where the float->int
conversion is undefined behaviour in C99). The Python side models x86-64 cvttss2si for those; pass
--in-contract to leave them out.
"""
import argparse
import ctypes
import os
import struct
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import foc_ctrl   # noqa: E402

F32 = np.float32


class In(ctypes.Structure):
    _fields_ = [("ia", ctypes.c_float), ("ib", ctypes.c_float), ("vdc", ctypes.c_float),
                ("w_ref", ctypes.c_float), ("theta_enc", ctypes.c_int32), ("enable", ctypes.c_uint8),
                ("closed_loop", ctypes.c_uint8)]


class Out(ctypes.Structure):
    _fields_ = [("duty_a", ctypes.c_float), ("duty_b", ctypes.c_float), ("duty_c", ctypes.c_float),
                ("id", ctypes.c_float), ("iq", ctypes.c_float), ("w_est", ctypes.c_float),
                ("fault", ctypes.c_uint8)]


def bits(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


FLOAT_EDGE = [0.0, -0.0, 1e-45, -1e-45, 1.1754944e-38, -1e-30, 1e-6, 0.999, -0.999, 1.0, -1.0, 12.0,
              -12.0, 19.0, 19.0000019, 20.0, -20.0, 40.0, 1e3, -1e3, 1e9, -1e9, 1e10]
FLOAT_HUGE = [3.4028235e38, -3.4028235e38, 1e20, -1e20, 1e12]
ANGLE_EDGE = [0, 1, -1, 0x7FFFFFFF, -0x80000000, -0x7FFFFFFF, 0x40000000, -0x40000000, 0x3FFFFFFF,
              0x00FFFFFF, 0x01000000, -0x01000000, 0x7F000000, -0x7F000000]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--steps", type=int, default=250000)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--lib", default=os.path.join(HERE, "..", "..", "..", "model", "foc", "build",
                                                  "libfoc_ctrl_mbd.so"))
    ap.add_argument("--in-contract", action="store_true", help="no inputs with |IN*SCALE| >= 2^63")
    a = ap.parse_args()
    lib = ctypes.CDLL(os.path.abspath(a.lib))
    lib.foc_ctrl_step.argtypes = [ctypes.POINTER(In), ctypes.POINTER(Out)]
    lib.foc_ctrl_init()
    py = foc_ctrl.make_py_controller()
    py.init()
    rng = np.random.default_rng(a.seed)
    cin, cout = In(), Out()
    floats = FLOAT_EDGE + ([] if a.in_contract else FLOAT_HUGE)

    ia = ib = 0.0
    theta = 0
    dth = 0
    n_fault = n_sat = 0
    seg_left, mode = 0, 0
    enable, closed, w_ref, vdc = 1, 0, 0.0, 24.0
    stats = {"fault_steps": 0, "enable_off": 0, "active": 0, "duty_floor": 0, "duty_ceil": 0}
    for k in range(a.steps):
        if seg_left <= 0:
            seg_left = int(rng.integers(50, 3000))
            mode = int(rng.choice([0, 0, 1, 1, 2, 3, 4, 5]))
            enable = int(rng.random() < 0.85)
            closed = int(rng.random() < 0.6)
            w_ref = float(F32(rng.choice([0.0, 100.0, -100.0, 300.0, 450.0, -450.0, 600.0, 1e4,
                                          rng.uniform(-500, 500)])))
            vdc = float(F32(rng.choice([24.0, 24.0, 12.0, 3.0, 0.5, 40.0, 0.0, rng.uniform(0, 36)])))
            dth = int(rng.integers(-0x08000000, 0x08000000))
        seg_left -= 1
        if rng.random() < 0.003:
            enable ^= 1
        if rng.random() < 0.001:
            closed ^= 1
        # currents: noisy sinusoid-like (mode 0/1/2), overcurrent bursts (3), pure garbage (4), edges (5)
        theta = (theta + dth + int(rng.integers(-50000, 50000)) + 2 ** 31) % 2 ** 32 - 2 ** 31
        if mode in (0, 1, 2):
            amp = (3.0, 9.0, 16.0)[mode]
            ph = theta * np.pi / 2 ** 31
            ia = float(F32(amp * np.cos(ph) + rng.normal(0, 0.3)))
            ib = float(F32(amp * np.cos(ph - 2.0944) + rng.normal(0, 0.3)))
        elif mode == 3:
            ia = float(F32(rng.normal(0, 25.0)))
            ib = float(F32(rng.normal(0, 25.0)))
        elif mode == 4:
            ia = float(F32(rng.choice(floats) if rng.random() < 0.5 else rng.uniform(-50, 50)))
            ib = float(F32(rng.choice(floats) if rng.random() < 0.5 else rng.uniform(-50, 50)))
        else:
            ia = float(F32(rng.choice(floats)))
            ib = float(F32(rng.choice(floats)))
        th_in = int(rng.choice(ANGLE_EDGE)) if (mode == 5 or rng.random() < 0.003) else theta
        vdc_in = float(F32(rng.choice(floats))) if rng.random() < 0.003 else float(F32(vdc + rng.normal(0, 0.1)))
        w_in = float(F32(rng.choice(floats))) if rng.random() < 0.003 else w_ref
        inp = dict(ia=ia, ib=ib, vdc=vdc_in, w_ref=w_in, theta_enc=th_in, enable=enable, closed_loop=closed)
        for f, v in inp.items():
            setattr(cin, f, v)
        lib.foc_ctrl_step(ctypes.byref(cin), ctypes.byref(cout))
        exp = py.step(inp)
        for f in ("duty_a", "duty_b", "duty_c", "id", "iq", "w_est"):
            got = getattr(cout, f)
            if bits(got) != bits(exp[f]):
                sys.exit(f"MISMATCH step {k} field {f}: C {got!r} ({bits(got):08x}) py {exp[f]!r} "
                         f"({bits(exp[f]):08x})\n  input {inp}")
        if cout.fault != exp["fault"]:
            sys.exit(f"MISMATCH step {k} field fault: C {cout.fault} py {exp['fault']}\n  input {inp}")
        stats["fault_steps"] += cout.fault
        stats["enable_off"] += (not enable)
        stats["active"] += bool(enable and not cout.fault)
        stats["duty_floor"] += cout.duty_a == 0.0
        stats["duty_ceil"] += cout.duty_a > 0.999
    print(f"OK: {a.steps} steps bit-identical (seed {a.seed}); coverage {stats}")


if __name__ == "__main__":
    main()
