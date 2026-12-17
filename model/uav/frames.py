"""Chapter 2: coordinate frames, rotations, airspeed/alpha/beta, wind triangle.

Conventions (Beard & McLain, uavbook):
  * Inertial/vehicle frames: North-East-Down (x north, y east, z down).
  * Body frame: x out the nose, y out the right wing, z out the belly.
  * R_a_to_b(...) transforms the COORDINATES of a fixed vector from frame a
    to frame b (a "frame rotation"), i.e. p_b = R @ p_a.  Not a vector rotation.
"""
import numpy as np

c, s = np.cos, np.sin


# ---- elementary frame rotations (right-handed rotation of the *frame*) ----
def rot_z(a):  # eq. for R_v^v1(psi), R_s^w(beta)
    return np.array([[c(a), s(a), 0.0],
                     [-s(a), c(a), 0.0],
                     [0.0, 0.0, 1.0]])


def rot_y(a):  # R_v1^v2(theta), R_b^s(alpha)
    return np.array([[c(a), 0.0, -s(a)],
                     [0.0, 1.0, 0.0],
                     [s(a), 0.0, c(a)]])


def rot_x(a):  # R_v2^b(phi)
    return np.array([[1.0, 0.0, 0.0],
                     [0.0, c(a), s(a)],
                     [0.0, -s(a), c(a)]])


def R_v_to_b(phi, theta, psi):
    """Vehicle -> body, 3-2-1 Euler angles. Eq. (2.4)."""
    return rot_x(phi) @ rot_y(theta) @ rot_z(psi)


def R_b_to_v(phi, theta, psi):
    return R_v_to_b(phi, theta, psi).T


def R_b_to_w(alpha, beta):
    """Body -> wind frame: R_s^w(beta) R_b^s(alpha), eq. after (2.7).
    Note R_b^s(alpha) = rot_y(-alpha): alpha is defined as a right-handed
    rotation about j^s from stability to body, so body->stability is the inverse."""
    return rot_z(beta) @ rot_y(-alpha)


# ---- airspeed, angle of attack, sideslip: eqs. (2.5)-(2.7) ----
def wind_body(phi, theta, psi, wind_ned):
    """Steady wind (n, e, d) expressed in the body frame."""
    return R_v_to_b(phi, theta, psi) @ np.asarray(wind_ned, float)


def airspeed_angles(vel_body, wind_body_):
    """Given ground velocity (u,v,w) and wind in body frame, return (Va, alpha, beta)."""
    ur, vr, wr = np.asarray(vel_body, float) - np.asarray(wind_body_, float)
    Va = np.sqrt(ur**2 + vr**2 + wr**2)
    alpha = np.arctan2(wr, ur)
    beta = np.arcsin(vr / Va) if Va > 0 else 0.0
    return Va, alpha, beta


def airspeed_body(Va, alpha, beta):
    """Eq. (2.6): body-frame components of airspeed vector."""
    return Va * np.array([c(alpha) * c(beta), s(beta), s(alpha) * c(beta)])


# ---- course / flight-path angle helpers (Fig 2.9) ----
def ground_vel_ned(Vg, chi, gamma):
    return Vg * np.array([c(chi) * c(gamma), s(chi) * c(gamma), -s(gamma)])
