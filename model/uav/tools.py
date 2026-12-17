"""Attitude utilities: Euler (3-2-1, psi-theta-phi) <-> unit quaternion <-> rotation matrices.

Quaternion convention: e = (e0, ex, ey, ez) with e0 the scalar part, describing the
rotation from the vehicle frame to the body frame (matches the gravity expression in
ch. 4: f_g^b = m g (2(ex ez - ey e0), 2(ey ez + ex e0), ez^2 + e0^2 - ex^2 - ey^2)).
"""
import numpy as np

c, s = np.cos, np.sin


def euler_to_quat(phi, theta, psi):
    cp, sp = c(phi / 2), s(phi / 2)
    ct, st = c(theta / 2), s(theta / 2)
    cy, sy = c(psi / 2), s(psi / 2)
    return np.array([cy * ct * cp + sy * st * sp,
                     cy * ct * sp - sy * st * cp,
                     cy * st * cp + sy * ct * sp,
                     sy * ct * cp - cy * st * sp])


def quat_to_euler(e):
    e0, ex, ey, ez = e
    phi = np.arctan2(2 * (e0 * ex + ey * ez), e0**2 + ez**2 - ex**2 - ey**2)
    theta = np.arcsin(np.clip(2 * (e0 * ey - ex * ez), -1.0, 1.0))
    psi = np.arctan2(2 * (e0 * ez + ex * ey), e0**2 + ex**2 - ey**2 - ez**2)
    return phi, theta, psi


def R_v_to_b_euler(phi, theta, psi):
    """Vehicle -> body rotation, eq. (2.4)."""
    cf, sf, ct, st, cy, sy = c(phi), s(phi), c(theta), s(theta), c(psi), s(psi)
    return np.array([
        [ct * cy, ct * sy, -st],
        [sf * st * cy - cf * sy, sf * st * sy + cf * cy, sf * ct],
        [cf * st * cy + sf * sy, cf * st * sy - sf * cy, cf * ct]])


def R_b_to_v_quat(e):
    """Body -> vehicle rotation from a unit quaternion."""
    e0, ex, ey, ez = e
    return np.array([
        [e0**2 + ex**2 - ey**2 - ez**2, 2 * (ex * ey - ez * e0), 2 * (ex * ez + ey * e0)],
        [2 * (ex * ey + ez * e0), e0**2 - ex**2 + ey**2 - ez**2, 2 * (ey * ez - ex * e0)],
        [2 * (ex * ez - ey * e0), 2 * (ey * ez + ex * e0), e0**2 - ex**2 - ey**2 + ez**2]])


def R_v_to_b_quat(e):
    return R_b_to_v_quat(e).T


def quat_dot(e, pqr):
    """Quaternion kinematics: e_dot = 1/2 Omega(pqr) e  (body rates p,q,r)."""
    p, q, r = pqr
    Om = np.array([[0, -p, -q, -r],
                   [p, 0, r, -q],
                   [q, -r, 0, p],
                   [r, q, -p, 0]])
    return 0.5 * Om @ e


def euler_rates(phi, theta, pqr):
    """Eq. (3.15): (phi_dot, theta_dot, psi_dot) from body rates."""
    p, q, r = pqr
    return np.array([p + q * s(phi) * np.tan(theta) + r * c(phi) * np.tan(theta),
                     q * c(phi) - r * s(phi),
                     (q * s(phi) + r * c(phi)) / c(theta)])
