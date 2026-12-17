"""Section 5.4/5.5: linear design models about a trim condition.

State-space models come from a central-difference Jacobian of the full nonlinear
Euler model (so they stay correct whenever you change the aero model); the book's
analytic coefficient tables are used only as cross-checks (see test_ch5.py).
"""
import numpy as np
from dynamics import f_euler
from aero import motor_thrust_torque, C_D

# index maps into x_h = (pn, pe, h, u, v, w, phi, theta, psi, p, q, r)
LON_X = [3, 5, 10, 7, 2]   # u, w, q, theta, h
LAT_X = [4, 9, 11, 6, 8]   # v, p, r, phi, psi
LON_U = [0, 3]             # delta_e, delta_t
LAT_U = [1, 2]             # delta_a, delta_r


def to_h(x):
    xh = np.array(x, float).copy()
    xh[2] = -xh[2]
    return xh


def f_h(P, xh, delta):
    """Euler model with altitude h = -pd as the state."""
    x = np.array(xh, float).copy()
    x[2] = -x[2]
    xd = f_euler(P, x, delta)
    xd[2] = -xd[2]
    return xd


def jacobians(P, x_trim, delta_trim, eps=1e-6):
    """Full 12x12 A and 12x4 B in x_h coordinates (central differences)."""
    xh, d = to_h(x_trim), np.array(delta_trim, float)
    A = np.zeros((12, 12))
    B = np.zeros((12, 4))
    for i in range(12):
        h = eps * max(1.0, abs(xh[i]))
        xp, xm = xh.copy(), xh.copy()
        xp[i] += h
        xm[i] -= h
        A[:, i] = (f_h(P, xp, d) - f_h(P, xm, d)) / (2 * h)
    for j in range(4):
        h = eps
        dp, dm = d.copy(), d.copy()
        dp[j] += h
        dm[j] -= h
        B[:, j] = (f_h(P, xh, dp) - f_h(P, xh, dm)) / (2 * h)
    return A, B


def state_space_models(P, x_trim, delta_trim):
    """Returns dict with A_lon, B_lon (x=(u,w,q,theta,h), u=(de,dt))
    and A_lat, B_lat (x=(v,p,r,phi,psi), u=(da,dr))."""
    A, B = jacobians(P, x_trim, delta_trim)
    return dict(A_lon=A[np.ix_(LON_X, LON_X)], B_lon=B[np.ix_(LON_X, LON_U)],
                A_lat=A[np.ix_(LAT_X, LAT_X)], B_lat=B[np.ix_(LAT_X, LAT_U)])


def transfer_function_coeffs(P, x_trim, delta_trim):
    """Eqs. (5.22), (5.23), (5.26), (5.27), (5.34) coefficients at the trim point."""
    u, v, w = x_trim[3:6]
    Va = np.sqrt(u * u + v * v + w * w)
    alpha = np.arctan2(w, u)
    de, dt = delta_trim[0], delta_trim[3]
    rho, S, b, c, m, Jy = P.rho, P.S_wing, P.b, P.c, P.mass, P.Jy
    k = 0.5 * rho * Va**2 * S

    # roll: p-dot coefficients C_p* = G3 C_ell* + G4 C_n*
    C_p_p = P.G3 * P.C_ell_p + P.G4 * P.C_n_p
    C_p_da = P.G3 * P.C_ell_delta_a + P.G4 * P.C_n_delta_a
    a_phi1 = -k * b * C_p_p * b / (2 * Va)
    a_phi2 = k * b * C_p_da

    # sideslip
    a_beta1 = -rho * Va * S / (2 * m) * P.C_Y_beta
    a_beta2 = rho * Va * S / (2 * m) * P.C_Y_delta_r

    # pitch
    kc = rho * Va**2 * c * S / (2 * Jy)
    a_theta1 = -kc * P.C_m_q * c / (2 * Va)
    a_theta2 = -kc * P.C_m_alpha
    a_theta3 = kc * P.C_m_delta_e

    # airspeed: dT/dVa and dT/ddelta_t by central difference
    h = 1e-4
    dT_dVa = (motor_thrust_torque(P, Va + h, dt)[0] - motor_thrust_torque(P, Va - h, dt)[0]) / (2 * h)
    dT_ddt = (motor_thrust_torque(P, Va, dt + h)[0] - motor_thrust_torque(P, Va, dt - h)[0]) / (2 * h)
    CD_eff = C_D(P, alpha) + P.C_D_delta_e * de   # C_D0 + C_Da alpha* + C_Dde de* of eq (5.34)
    a_V1 = rho * Va * S / m * CD_eff - dT_dVa / m
    a_V2 = dT_ddt / m
    theta_star = x_trim[7]
    a_V3 = P.gravity * np.cos(theta_star - alpha)
    return dict(a_phi1=a_phi1, a_phi2=a_phi2, a_beta1=a_beta1, a_beta2=a_beta2,
                a_theta1=a_theta1, a_theta2=a_theta2, a_theta3=a_theta3,
                a_V1=a_V1, a_V2=a_V2, a_V3=a_V3, Va=Va, alpha=alpha)


def mode_report(A_lon, A_lat):
    """Eigenvalues of A_lon / A_lat plus the reduced-order approximations of 5.5.4.
    A_lon is in w-form (5.49): entries Z_w, M_q, M_w, Z_q, X_u, ... are read straight off."""
    ev_lon, ev_lat = np.linalg.eigvals(A_lon), np.linalg.eigvals(A_lat)
    Zw, Zq, Mw, Mq = A_lon[1, 1], A_lon[1, 2], A_lon[2, 1], A_lon[2, 2]
    disc = ((Zw + Mq) / 2) ** 2 - (Mq * Zw - Mw * Zq)
    short = (Zw + Mq) / 2 + np.array([1, -1]) * np.sqrt(complex(disc))
    Yv, Nr, Nv, Yr = A_lat[0, 0], A_lat[2, 2], A_lat[2, 0], A_lat[0, 2]
    # these use beta-form entries: scale v-form by Va (see eq 5.43): Yr/Va etc. -> use v-form directly
    dutch_disc = ((Yv + Nr) / 2) ** 2 - (Yv * Nr - Nv * Yr)
    dutch = (Yv + Nr) / 2 + np.array([1, -1]) * np.sqrt(complex(dutch_disc))
    Lp, Lv, Lr = A_lat[1, 1], A_lat[1, 0], A_lat[1, 2]
    # Book's spiral approx (5.53-5.54) omits the side-force (gravity) equation, so only its
    # SIGN is meaningful; magnitude is typically off by 10-100x.  spiral_charpoly is the
    # small-root estimate of the (v, p, r, phi) characteristic polynomial,
    #   s^4 + c1 s^3 + c2 s^2 + c3 s + c4 = 0,  |lambda_spiral| << others  =>  lambda ~ -c4/c3,
    # which keeps the gravity coupling and is typically within ~1% of the true eigenvalue.
    c = np.poly(A_lat[:4, :4])   # LAT_X order v, p, r, phi (psi, last, is a pure integrator)
    return dict(eig_lon=ev_lon, eig_lat=ev_lat, short_period_approx=short,
                dutch_roll_approx=dutch, roll_approx=Lp,
                spiral_approx=(Nr * Lv - Nv * Lr) / Lv,
                spiral_charpoly=-c[4] / c[3])
