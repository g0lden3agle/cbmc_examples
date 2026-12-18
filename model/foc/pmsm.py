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

Gate-off (`Pmsm.step_gate_off`): every leg is a diode pair to the (ideal source/sink) bus. A phase with
i > 0 is clamped to 0 V by its low-side diode, i < 0 to vdc by its high-side diode, a phase at i = 0 is
open and floats at v_neutral + e_x until that would leave [0, vdc]. The winding is integrated in the abc
frame (Ld = Lq assumed, L = mean) with zero-crossing events so a current never reverses through a diode.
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

    # ---- gate-off (all six switches open; diode bridge only)
    def _mode(self, i, e, vdc):
        """Conduction state per phase: +1 low diode (i > 0), -1 high diode (i < 0), 0 open; and v_neutral."""
        s = [0 if abs(k) < 1e-12 else (1 if k > 0 else -1) for k in i]
        vx = lambda sk: 0.0 if sk > 0 else vdc
        vn = 0.0
        for _ in range(4):
            C = [k for k in range(3) if s[k]]
            vn = sum(vx(s[k]) - e[k] for k in C) / len(C) if C else 0.5 * vdc - 0.5 * (max(e) + min(e))
            changed = False
            for k in range(3):
                if not s[k]:
                    v = vn + e[k]
                    if v > vdc:
                        s[k], changed = -1, True
                    elif v < 0.0:
                        s[k], changed = 1, True
            if not changed:
                break
        C = [k for k in range(3) if s[k]]
        vn = sum(vx(s[k]) - e[k] for k in C) / len(C) if C else 0.5 * vdc - 0.5 * (max(e) + min(e))
        return s, vn

    def _emf(self, wm, th_m):
        P = self.P
        th_e = P.pp * th_m
        k = P.pp * wm * P.psi
        return inv_clarke(-k * math.sin(th_e), k * math.cos(th_e))

    def _deriv_off(self, y, s, vdc, TL):
        P = self.P
        L = 0.5 * (P.Ld + P.Lq)
        i, wm, th_m = y[:3], y[3], y[4]
        e = self._emf(wm, th_m)
        C = [k for k in range(3) if s[k]]
        di = [0.0, 0.0, 0.0]
        if C:
            vx = [0.0 if s[k] > 0 else vdc for k in range(3)]
            vn = sum(vx[k] - e[k] for k in C) / len(C)
            for k in C:
                di[k] = (vx[k] - vn - P.Rs * i[k] - e[k]) / L
        al, be = clarke(i[0], i[1])
        i_d, i_q = park(al, be, P.pp * th_m)
        Te = 1.5 * P.pp * (P.psi * i_q + (P.Ld - P.Lq) * i_d * i_q)
        dw = (Te - P.B * wm - P.Tc * math.tanh(wm / 0.5) - TL) / P.J
        return [di[0], di[1], di[2], dw, wm]

    def step_gate_off(self, vdc, TL=0.0, ts=TS):
        """Advance one sample with all gates off (v_dist is not applied). Bus = ideal source/sink."""
        P = self.P
        i = list(inv_clarke(*inv_park(self.x[0], self.x[1], self.theta_e)))
        i = [0.0 if abs(k) < 1e-9 else k for k in i]
        y = i + [self.x[2], self.x[3]]
        rem, hs = ts, ts / P.substeps
        for _ in range(100 * P.substeps):
            if rem <= 1e-12 * ts:
                break
            h = min(rem, hs)
            s, _vn = self._mode(y[:3], self._emf(y[3], y[4]), vdc)
            if sum(1 for k in s if k) == 1 and abs(y[[k for k in range(3) if s[k]][0]]) < 1e-9:
                y[:3] = [0.0, 0.0, 0.0]
                s = [0, 0, 0]
            f = lambda v: self._deriv_off(v, s, vdc, TL)
            for _try in range(2):
                k1 = f(y)
                k2 = f([a + 0.5 * h * b for a, b in zip(y, k1)])
                k3 = f([a + 0.5 * h * b for a, b in zip(y, k2)])
                k4 = f([a + h * b for a, b in zip(y, k3)])
                yn = [a + h / 6.0 * (b + 2 * c + 2 * d + g) for a, b, c, d, g in zip(y, k1, k2, k3, k4)]
                # zero-crossing event: a clamped phase current reaching 0 (never reverse through a diode)
                fr, kc = 1.0, None
                for k in range(3):
                    if s[k] and yn[k] * s[k] < 0.0 and y[k] * s[k] > 1e-12:
                        fr_k = y[k] / (y[k] - yn[k])
                        if fr_k < fr:
                            fr, kc = fr_k, k
                if kc is None or _try:
                    break
                h *= fr
            cross = [k for k in range(3) if s[k] and yn[k] * s[k] <= 1e-12]
            if kc is not None and kc not in cross:
                cross.append(kc)
            for k in cross:
                yn[k] = 0.0
            C = [k for k in range(3) if s[k] and k not in cross]
            if cross and C:                          # restore sum(i) = 0 over the still-conducting phases
                m = sum(yn[k] for k in C) / len(C)
                for k in C:
                    yn[k] -= m
                if len(C) == 1:
                    yn[C[0]] = 0.0
            y = yn
            rem -= h
        al, be = clarke(y[0], y[1])
        i_d, i_q = park(al, be, P.pp * y[4])
        self.x = np.array([i_d, i_q, y[3], y[4]])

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
