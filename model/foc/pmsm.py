"""PMSM in the rotor (dq) frame + averaged three-phase inverter + DC-bus source.

Conventions (same as the controller's Clarke/Park, amplitude invariant):
  i_alpha = ia, i_beta = (ia + 2 ib)/sqrt(3),  id = i_a cos + i_b sin, iq = -i_a sin + i_b cos
  Ld did/dt = vd - Rs id + we Lq iq
  Lq diq/dt = vq - Rs iq - we Ld id - we psi
  Te = 1.5 pp (psi iq + (Ld - Lq) id iq),  J dwm/dt = Te - B wm - Tc tanh(wm/w0) - TL
  d(theta_e)/dt = pp wm
Inverter: leg voltage = duty*vdc, motor sees leg voltage minus the common mode (mean of the three
legs), so zero-sequence injection (min-max) has no effect on the currents. Duties are held for a
whole sample (ZOH); the dq equations are integrated with RK4 sub-steps, with the abc->dq rotation
evaluated at the sub-step rotor angle.
"""
import math

import numpy as np

from params import MotorParams, TS

S3 = np.sqrt(3.0)


def clarke(a, b):
    return a, (a + 2.0 * b) / S3


def inv_clarke(al, be):
    return al, -0.5 * al + 0.5 * S3 * be, -0.5 * al - 0.5 * S3 * be


def park(al, be, th):
    c, s = np.cos(th), np.sin(th)
    return al * c + be * s, -al * s + be * c


def inv_park(d, q, th):
    c, s = np.cos(th), np.sin(th)
    return d * c - q * s, d * s + q * c


def line_to_neutral(duties, vdc):
    m = (duties[0] + duties[1] + duties[2]) / 3.0
    return tuple((d - m) * vdc for d in duties)


class DcBus:
    """Ideal source with an optional piecewise-linear sag profile [(t, V), ...]."""

    def __init__(self, vdc, profile=None):
        self.vdc, self.profile = vdc, profile

    def v(self, t):
        if not self.profile:
            return self.vdc
        tt, vv = zip(*self.profile)
        return float(np.interp(t, tt, vv))


class Pmsm:
    """State x = [id, iq, wm, theta_m]; theta_m is the unwrapped mechanical angle."""

    def __init__(self, P=None, x0=None):
        self.P = P or MotorParams()
        self.x = np.array(x0 if x0 is not None else [0.0, 0.0, 0.0, 0.0], float)

    def deriv(self, x, v_ab, TL, v_dist):
        P = self.P
        i_d, i_q, wm, th_m = x
        th_e = P.pp * th_m
        c, sn = math.cos(th_e), math.sin(th_e)
        vd = v_ab[0] * c + v_ab[1] * sn + v_dist[0]
        vq = -v_ab[0] * sn + v_ab[1] * c + v_dist[1]
        we = P.pp * wm
        did = (vd - P.Rs * i_d + we * P.Lq * i_q) / P.Ld
        diq = (vq - P.Rs * i_q - we * P.Ld * i_d - we * P.psi) / P.Lq
        Te = 1.5 * P.pp * (P.psi * i_q + (P.Ld - P.Lq) * i_d * i_q)
        dw = (Te - P.B * wm - P.Tc * math.tanh(wm / 0.5) - TL) / P.J
        return (did, diq, dw, wm)

    def step(self, duties, vdc, TL=0.0, v_dist=(0.0, 0.0), ts=TS):
        """Advance one controller sample with held duties. v_dist: extra dq voltage (winding fault)."""
        P = self.P
        va, vb, vc = line_to_neutral(duties, vdc)
        v_ab = (va, (vb - vc) / S3)                # alpha-beta of the phase voltages
        h = ts / P.substeps
        x = tuple(self.x)
        f = self.deriv
        for _ in range(P.substeps):
            k1 = f(x, v_ab, TL, v_dist)
            k2 = f([a + 0.5 * h * b for a, b in zip(x, k1)], v_ab, TL, v_dist)
            k3 = f([a + 0.5 * h * b for a, b in zip(x, k2)], v_ab, TL, v_dist)
            k4 = f([a + h * b for a, b in zip(x, k3)], v_ab, TL, v_dist)
            x = tuple(a + h / 6.0 * (b + 2 * c_ + 2 * d_ + e) for a, b, c_, d_, e in zip(x, k1, k2, k3, k4))
        self.x = np.array(x)

    # ---- measurements / truth
    @property
    def theta_e(self):
        return self.P.pp * self.x[3]

    def phase_currents(self):
        al, be = inv_park(self.x[0], self.x[1], self.theta_e)
        return inv_clarke(al, be)

    def torque(self):
        P = self.P
        return 1.5 * P.pp * (P.psi * self.x[1] + (P.Ld - P.Lq) * self.x[0] * self.x[1])
