"""Section 5.3 / Appendix F style trim: steady (climbing/turning) flight, no wind.

Unknowns z = (alpha, beta, phi, theta, delta_e, delta_a, delta_r, delta_t).
Given Va*, gamma* (and optionally turn radius R*) we require
    xdot = (don't care, don't care, -Va sin(gamma), 0,0,0, 0,0, psi_dot*, 0,0,0)
and solve the nonlinear least-squares problem for z.
"""
import numpy as np
from scipy.optimize import least_squares
from dynamics import f_euler


def _state_from_z(Va, gamma, R, z):
    alpha, beta, phi, theta = z[:4]
    u = Va * np.cos(alpha) * np.cos(beta)
    v = Va * np.sin(beta)
    w = Va * np.sin(alpha) * np.cos(beta)
    psi_dot = 0.0 if np.isinf(R) else Va * np.cos(gamma) / R
    p = -psi_dot * np.sin(theta)
    q = psi_dot * np.sin(phi) * np.cos(theta)
    r = psi_dot * np.cos(phi) * np.cos(theta)
    x = np.array([0, 0, 0, u, v, w, phi, theta, 0.0, p, q, r])
    return x, psi_dot


def compute_trim(P, Va, gamma=0.0, R=np.inf, z0=None):
    """Returns (x_trim[12], delta_trim[4], info). x_trim uses pd=0, psi=0 (position/heading free)."""
    if z0 is None:
        z0 = np.array([0.05, 0.0, 0.0, 0.05, -0.1, 0.0, 0.0, 0.5])

    def resid(z):
        x, psi_dot = _state_from_z(Va, gamma, R, z)
        xd = f_euler(P, x, z[4:8])
        target = np.zeros(12)
        target[2] = -Va * np.sin(gamma)        # pd_dot = -h_dot
        target[8] = psi_dot
        idx = [2, 3, 4, 5, 6, 7, 8, 9, 10, 11]  # pn_dot, pe_dot are don't-care
        return (xd - target)[idx]

    lo = [-np.pi / 4, -np.pi / 4, -np.pi / 2, -np.pi / 2, -1, -1, -1, 0.0]
    hi = [np.pi / 4, np.pi / 4, np.pi / 2, np.pi / 2, 1, 1, 1, 1.0]
    sol = least_squares(resid, z0, bounds=(lo, hi), xtol=1e-14, ftol=1e-14, gtol=1e-14)
    x, _ = _state_from_z(Va, gamma, R, sol.x)
    info = dict(alpha=sol.x[0], beta=sol.x[1], residual=np.linalg.norm(sol.fun), success=sol.success)
    return x, sol.x[4:8].copy(), info
