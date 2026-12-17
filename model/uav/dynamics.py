"""Chapter 3/4/5 dynamics.

Two equivalent 6-DOF models share the same translational/rotational dynamics:

  * quaternion model, 13 states  x = (pn,pe,pd, u,v,w, e0,ex,ey,ez, p,q,r)   -> simulation
  * Euler model,      12 states  x = (pn,pe,pd, u,v,w, phi,theta,psi, p,q,r) -> trim/linearize

`Mav.step(delta, Ts, ...)` is the harness-facing call: inputs are held constant
(zero-order hold) for Ts seconds while the plant integrates with its own smaller
RK4 sub-steps, exactly like a sampled controller sees a continuous plant.
"""
import numpy as np
from params import P0, INIT
from tools import (euler_to_quat, quat_to_euler, R_b_to_v_quat, R_v_to_b_quat,
                   R_v_to_b_euler, quat_dot, euler_rates)
from aero import forces_moments


# ---------------------------------------------------------------- ch. 3 core
def uvw_dot(P, uvw, pqr, f):
    """Eq. (3.14)."""
    u, v, w = uvw
    p, q, r = pqr
    return np.array([r * v - q * w, p * w - r * u, q * u - p * v]) + np.asarray(f) / P.mass


def pqr_dot(P, pqr, m):
    """Eq. (3.16) with the Gamma coefficients."""
    p, q, r = pqr
    l, mm, n = m
    return np.array([P.G1 * p * q - P.G2 * q * r + P.G3 * l + P.G4 * n,
                     P.G5 * p * r - P.G6 * (p * p - r * r) + mm / P.Jy,
                     P.G7 * p * q - P.G1 * q * r + P.G4 * l + P.G8 * n])


def rigid_body_quat(P, x, fm):
    """13-state derivative given body forces/moments fm = (fx,fy,fz,Mx,My,Mz)."""
    uvw, e, pqr = x[3:6], x[6:10], x[10:13]
    xd = np.empty(13)
    xd[0:3] = R_b_to_v_quat(e) @ uvw                    # (3.1)
    xd[3:6] = uvw_dot(P, uvw, pqr, fm[:3])
    xd[6:10] = quat_dot(e, pqr)
    xd[10:13] = pqr_dot(P, pqr, fm[3:])
    return xd


def f_quat(P, x, delta, wind_ned=(0, 0, 0), gust_b=(0, 0, 0)):
    R_vb = R_v_to_b_quat(x[6:10])
    fm, _ = forces_moments(P, x[3:6], x[10:13], R_vb, delta, wind_ned, gust_b)
    return rigid_body_quat(P, x, fm)


def f_euler(P, x, delta, wind_ned=(0, 0, 0), gust_b=(0, 0, 0)):
    """Eqs. (5.1)-(5.12): 12-state Euler-angle model (position state is pd, not h)."""
    uvw, (phi, theta, psi), pqr = x[3:6], x[6:9], x[9:12]
    R_vb = R_v_to_b_euler(phi, theta, psi)
    fm, _ = forces_moments(P, uvw, pqr, R_vb, delta, wind_ned, gust_b)
    xd = np.empty(12)
    xd[0:3] = R_vb.T @ uvw
    xd[3:6] = uvw_dot(P, uvw, pqr, fm[:3])
    xd[6:9] = euler_rates(phi, theta, pqr)
    xd[9:12] = pqr_dot(P, pqr, fm[3:])
    return xd


def rk4_step(f, x, h):
    k1 = f(x)
    k2 = f(x + 0.5 * h * k1)
    k3 = f(x + 0.5 * h * k2)
    k4 = f(x + h * k3)
    return x + h / 6.0 * (k1 + 2 * k2 + 2 * k3 + k4)


def make_state(pn=0, pe=0, pd=-100.0, u=25.0, v=0, w=0, phi=0, theta=0, psi=0, p=0, q=0, r=0):
    return np.concatenate([[pn, pe, pd, u, v, w], euler_to_quat(phi, theta, psi), [p, q, r]])


# ------------------------------------------------------------------- the sim
class Mav:
    def __init__(self, P=P0, x0=None, dt_max=0.005):
        self.P = P
        self.x = make_state(**INIT) if x0 is None else np.array(x0, float)
        self.dt_max = dt_max
        self.t = 0.0

    def step_fm(self, fm, Ts):
        """Ch. 3 style: apply explicit body forces/moments for Ts seconds."""
        n = max(1, int(np.ceil(Ts / self.dt_max)))
        h = Ts / n
        for _ in range(n):
            self.x = rk4_step(lambda x: rigid_body_quat(self.P, x, fm), self.x, h)
            self._normalize()
        self.t += Ts

    def step(self, delta, Ts, wind_ned=(0, 0, 0), gust_b=(0, 0, 0)):
        """Ch. 4 style: ZOH on surface/throttle commands and wind for Ts seconds.
        Forces are re-evaluated at every RK4 stage (not frozen over the step)."""
        n = max(1, int(np.ceil(Ts / self.dt_max)))
        h = Ts / n
        for _ in range(n):
            self.x = rk4_step(lambda x: f_quat(self.P, x, delta, wind_ned, gust_b), self.x, h)
            self._normalize()
        self.t += Ts

    def _normalize(self):
        self.x[6:10] /= np.linalg.norm(self.x[6:10])

    # -- convenience readouts
    def euler(self):
        return quat_to_euler(self.x[6:10])

    def true_state(self, delta=(0, 0, 0, 0), wind_ned=(0, 0, 0), gust_b=(0, 0, 0)):
        """Dictionary of the 'true states' the autopilot chapters will want."""
        x = self.x
        R_vb = R_v_to_b_quat(x[6:10])
        _, air = forces_moments(self.P, x[3:6], x[10:13], R_vb, delta, wind_ned, gust_b)
        vg_ned = R_vb.T @ x[3:6]
        Vg = np.linalg.norm(vg_ned)
        phi, theta, psi = self.euler()
        return dict(pn=x[0], pe=x[1], h=-x[2], Va=air["Va"], alpha=air["alpha"],
                    beta=air["beta"], phi=phi, theta=theta, psi=psi,
                    Vg=Vg, gamma=np.arcsin(-vg_ned[2] / Vg) if Vg > 0 else 0.0,
                    chi=np.arctan2(vg_ned[1], vg_ned[0]),
                    p=x[10], q=x[11], r=x[12],
                    wn=wind_ned[0], we=wind_ned[1])
