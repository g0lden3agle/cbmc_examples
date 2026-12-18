"""Plain float64 FOC with the controller I/O of foc_ctrl_io.h (`--ctrl ref`).

A sanity reference for the harness and scenarios, not the X2C design: same signal flow (Clarke, Park,
encoder / open-loop angle, speed estimate from angle differences, speed PI, d/q PI with decoupling,
circle limitation, DC-bus compensation, min-max modulation, over-current latch), in floating point.
"""
import math

import numpy as np

from params import TS, I_TRIP, I_Q_MAX

PP, RS, L, PSI = 4, 0.3, 0.5e-3, 7e-3
J, KT = 2e-5, 1.5 * 4 * 7e-3
WC = 2 * math.pi * 1500.0          # current-loop bandwidth [rad/s]
WS = 2 * math.pi * 30.0            # speed-loop bandwidth [rad/s]
KP_I, KI_I = WC * L, WC * RS
KP_W, KI_W = J * WS / KT, J * WS * WS / (4 * KT)
ACC = 3000.0                       # w_ref rate limit [rad/s^2]
W_TAU = 2e-3                       # speed filter time constant [s]
S3 = math.sqrt(3.0)


def _sat(x, lo, hi):
    return min(max(x, lo), hi)


class RefController:
    name = "ref"

    def __init__(self):
        self.init()

    def init(self):
        self.th_ol = 0.0; self.w_rl = 0.0; self.th_prev = 0.0; self.w_est = 0.0
        self.i_w = 0.0; self.i_d = 0.0; self.i_q = 0.0; self.fault = 0; self.first = True

    def step(self, u):
        enable = bool(u["enable"])
        vdc = max(u["vdc"], 1.0)
        th_enc = u["theta_enc"] * math.pi / 2**31
        c, s = math.cos(th_enc), math.sin(th_enc)
        ia, ib = u["ia"], u["ib"]
        ial, ibe = ia, (ia + 2 * ib) / S3
        # speed estimate (always from the encoder)
        dth = (th_enc - self.th_prev + math.pi) % (2 * math.pi) - math.pi
        self.th_prev = th_enc
        if self.first:
            dth, self.first = 0.0, False
        self.w_est += (dth / TS / PP - self.w_est) * TS / W_TAU
        # angle used for the transforms
        closed = bool(u["closed_loop"])
        th = th_enc if closed else self.th_ol
        c, s = math.cos(th), math.sin(th)
        idm, iqm = ial * c + ibe * s, -ial * s + ibe * c
        # protection
        if enable and math.hypot(idm, iqm) > I_TRIP:
            self.fault = 1
        if not enable:
            self.fault = 0
        active = enable and not self.fault
        # rate-limited speed reference, open-loop angle
        step = ACC * TS
        self.w_rl += _sat(u["w_ref"] - self.w_rl, -step, step)
        if not active:
            self.w_rl, self.i_w, self.i_d, self.i_q = 0.0, 0.0, 0.0, 0.0
            self.th_ol = th_enc          # hand over seamlessly when (re)enabled
            return dict(duty_a=0.5, duty_b=0.5, duty_c=0.5, id=idm, iq=iqm, w_est=self.w_est,
                        fault=self.fault)
        self.th_ol += self.w_rl * PP * TS
        self.th_ol = (self.th_ol + math.pi) % (2 * math.pi) - math.pi
        # speed loop
        e = self.w_rl - self.w_est
        iq_ref = _sat(KP_W * e + self.i_w, -I_Q_MAX, I_Q_MAX)
        if abs(KP_W * e + self.i_w) < I_Q_MAX or (e * (KP_W * e + self.i_w) < 0):
            self.i_w += KI_W * e * TS
        id_ref = 0.0
        # current loops with decoupling
        we = PP * self.w_est
        vmax = vdc / S3 * 0.95
        ed, eq = id_ref - idm, iq_ref - iqm
        vd_u = KP_I * ed + self.i_d - we * L * iqm
        vq_u = KP_I * eq + self.i_q + we * (L * idm + PSI)
        vmag = math.hypot(vd_u, vq_u)
        k = 1.0 if vmag <= vmax else vmax / vmag
        vd, vq = vd_u * k, vq_u * k
        if k >= 1.0:                     # integrate only when not limited
            self.i_d += KI_I * ed * TS
            self.i_q += KI_I * eq * TS
        # inverse Park/Clarke, min-max injection
        va = vd * c - vq * s
        vbe = vd * s + vq * c
        v = (va, -0.5 * va + 0.5 * S3 * vbe, -0.5 * va - 0.5 * S3 * vbe)
        v0 = -0.5 * (max(v) + min(v))
        d = [_sat(0.5 + (x + v0) / vdc, 0.0, 1.0 - 2**-24) for x in v]
        return dict(duty_a=d[0], duty_b=d[1], duty_c=d[2], id=idm, iq=iqm, w_est=self.w_est,
                    fault=self.fault)


def make():
    return RefController()
