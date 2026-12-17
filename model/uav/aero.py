"""Chapter 4: gravity, aerodynamic and propulsion forces/moments, airdata with wind.

Everything is a pure function of (state pieces, inputs) so the same code serves the
quaternion simulator (ch. 3/4), the Euler-angle model used for trim and
linearization (ch. 5), and any future harness.
"""
import numpy as np

# delta ordering everywhere: (delta_e, delta_a, delta_r, delta_t)


def airdata(uvw, R_vb, wind_ned, gust_b):
    """Eqs. (2.5)-(2.7) + 4.4: total wind in body frame -> (Va, alpha, beta, wind_b)."""
    wind_b = R_vb @ np.asarray(wind_ned, float) + np.asarray(gust_b, float)
    ur, vr, wr = np.asarray(uvw, float) - wind_b
    Va = np.sqrt(ur**2 + vr**2 + wr**2)
    if Va < 1e-9:
        return 0.0, 0.0, 0.0, wind_b
    return Va, np.arctan2(wr, ur), np.arcsin(np.clip(vr / Va, -1.0, 1.0)), wind_b


def sigma(P, alpha):
    """Stall blending function, eq. (4.10)."""
    a = np.exp(-P.M * (alpha - P.alpha0))
    d = np.exp(P.M * (alpha + P.alpha0))
    return (1 + a + d) / ((1 + a) * (1 + d))


def C_L(P, alpha):
    """Eq. (4.9): linear lift blended into the flat-plate model at stall."""
    sg = sigma(P, alpha)
    flat = 2 * np.sign(alpha) * np.sin(alpha) ** 2 * np.cos(alpha)
    return (1 - sg) * (P.C_L_0 + P.C_L_alpha * alpha) + sg * flat


def C_D(P, alpha):
    """Eq. (4.11): parasitic + induced drag."""
    return P.C_D_p + (P.C_L_0 + P.C_L_alpha * alpha) ** 2 / (np.pi * P.e * P.AR)


def motor_thrust_torque(P, Va, delta_t):
    """Algorithm 4.1: returns (T_p, Q_p, Omega_p)."""
    Vin = P.V_max * delta_t                                   # (4.22)
    D = P.D_prop
    a = P.rho * D**5 / (2 * np.pi) ** 2 * P.C_Q0
    b = P.rho * D**4 / (2 * np.pi) * P.C_Q1 * Va + P.KQ * P.KV / P.R_motor
    cc = P.rho * D**3 * P.C_Q2 * Va**2 - P.KQ / P.R_motor * Vin + P.KQ * P.i0
    Omega = (-b + np.sqrt(max(b * b - 4 * a * cc, 0.0))) / (2 * a)      # (4.21)
    T = (P.rho * D**4 * P.C_T0 / (4 * np.pi**2) * Omega**2
         + P.rho * D**3 * P.C_T1 * Va / (2 * np.pi) * Omega
         + P.rho * D**2 * P.C_T2 * Va**2)                                # (4.17)
    Q = (P.rho * D**5 * P.C_Q0 / (4 * np.pi**2) * Omega**2
         + P.rho * D**4 * P.C_Q1 * Va / (2 * np.pi) * Omega
         + P.rho * D**3 * P.C_Q2 * Va**2)                                # (4.18)
    return T, Q, Omega


def forces_moments(P, uvw, pqr, R_vb, delta, wind_ned=(0, 0, 0), gust_b=(0, 0, 0)):
    """Total body-frame force (fx,fy,fz) and moment (Mx,My,Mz): eqs. (4.24)-(4.26).

    Returns (fm[6], dict(Va, alpha, beta)).
    """
    de, da, dr, dt = delta
    p, q, r = pqr
    Va, alpha, beta, _ = airdata(uvw, R_vb, wind_ned, gust_b)
    Vs = max(Va, 1e-6)                       # safe divisor
    qbar = 0.5 * P.rho * Va**2 * P.S_wing
    ca, sa = np.cos(alpha), np.sin(alpha)
    cq = P.c * q / (2 * Vs)                  # nondimensional pitch rate
    bp = P.b * p / (2 * Vs)
    br = P.b * r / (2 * Vs)

    CL, CD = C_L(P, alpha), C_D(P, alpha)
    CX = -CD * ca + CL * sa
    CXq = -P.C_D_q * ca + P.C_L_q * sa
    CXde = -P.C_D_delta_e * ca + P.C_L_delta_e * sa
    CZ = -CD * sa - CL * ca
    CZq = -P.C_D_q * sa - P.C_L_q * ca
    CZde = -P.C_D_delta_e * sa - P.C_L_delta_e * ca

    fg = P.mass * P.gravity * R_vb[:, 2]     # gravity in body frame
    Tp, Qp, _ = motor_thrust_torque(P, Va, dt)

    fx = fg[0] + Tp + qbar * (CX + CXq * cq + CXde * de)
    fy = fg[1] + qbar * (P.C_Y_0 + P.C_Y_beta * beta + P.C_Y_p * bp + P.C_Y_r * br
                         + P.C_Y_delta_a * da + P.C_Y_delta_r * dr)
    fz = fg[2] + qbar * (CZ + CZq * cq + CZde * de)

    Mx = qbar * P.b * (P.C_ell_0 + P.C_ell_beta * beta + P.C_ell_p * bp + P.C_ell_r * br
                       + P.C_ell_delta_a * da + P.C_ell_delta_r * dr) - Qp
    My = qbar * P.c * (P.C_m_0 + P.C_m_alpha * alpha + P.C_m_q * cq + P.C_m_delta_e * de)
    Mz = qbar * P.b * (P.C_n_0 + P.C_n_beta * beta + P.C_n_p * bp + P.C_n_r * br
                       + P.C_n_delta_a * da + P.C_n_delta_r * dr)
    return (np.array([fx, fy, fz, Mx, My, Mz]),
            dict(Va=Va, alpha=alpha, beta=beta, Tp=Tp, Qp=Qp))
