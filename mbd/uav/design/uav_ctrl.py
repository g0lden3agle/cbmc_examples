"""The UAV controller, as an X2C block graph (Float32, Ts = 10 ms).

Structure (book Fig. 1.1 minus the planner/manager, which stay in the Python harness):

    sensors --> [est]  Ch 8: LPF inversion of gyro/pressure (8.3), 2-state attitude EKF (8.8) with
                  |     gating, fixed-gain GPS smoother propagating position/course between fixes
                  |     truth-bypass switch (mode_est) so Ch 6 can be checked on true states
                  v
    path ---->  [guide] Ch 10: straight-line (Alg. 5) and orbit (Alg. 6) following, orbit roll
                  |     feedforward (10.18); or direct Va/h/chi commands (mode_guide = 0)
                  v
                [lat]   Ch 6.1.1: course PI -> roll PD -> aileron, washout yaw damper -> rudder
                [lon]   Ch 6.1.2: altitude PI -> pitch PD -> elevator, airspeed PI -> throttle
                        or Ch 6.2 TECS (mode_lon = 1): energy PI -> throttle, balance PI -> pitch

The I/O lists below are the controller interface (see doc/uav/controller_interface.md); the C
header model/uav/uav_ctrl_io.h is generated from them by `python3 gen_io.py`.
"""
import os
import sys
from dataclasses import dataclass, field

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", "model", "uav"))
sys.path.insert(0, HERE)

from x2cgraph import Graph  # noqa: E402

TS = 0.01

# ------------------------------------------------------------------------------------------------ I/O
# (name, unit, description). Order is the interface order (C struct field order).
INPUTS = [
    ("gyro_x", "rad/s", "rate gyro x (7.4)"),
    ("gyro_y", "rad/s", "rate gyro y"),
    ("gyro_z", "rad/s", "rate gyro z"),
    ("accel_x", "m/s^2", "accelerometer x, specific force (7.2)"),
    ("accel_y", "m/s^2", "accelerometer y"),
    ("accel_z", "m/s^2", "accelerometer z"),
    ("static_pres", "Pa", "absolute pressure sensor, ground-referenced: rho g h_AGL (7.8)"),
    ("diff_pres", "Pa", "differential (pitot) pressure: rho Va^2 / 2 (7.9)"),
    ("gps_n", "m", "GPS north (7.15), held between fixes"),
    ("gps_e", "m", "GPS east (7.16)"),
    ("gps_h", "m", "GPS altitude (unused by the simple estimator, kept for later filters)"),
    ("gps_Vg", "m/s", "GPS ground speed (7.22)"),
    ("gps_course", "rad", "GPS course angle (7.23)"),
    ("mode_est", "-", ">= 0.5: use true_* inputs instead of the estimator (Ch 6 checks)"),
    ("mode_guide", "-", ">= 0.5: follow the path inputs (Ch 10); else track cmd_h/cmd_chi"),
    ("mode_lon", "-", ">= 0.5: TECS (6.2); else successive loop closure (6.1.2)"),
    ("cmd_Va", "m/s", "commanded airspeed (all modes)"),
    ("cmd_h", "m", "commanded altitude (mode_guide = 0)"),
    ("cmd_chi", "rad", "commanded course (mode_guide = 0), any value, wrapped internally"),
    ("path_type", "-", ">= 0.5: orbit; else straight line"),
    ("path_r_n", "m", "line origin r (Alg. 5), north"),
    ("path_r_e", "m", "line origin, east"),
    ("path_r_d", "m", "line origin, down"),
    ("path_q_n", "-", "line direction q (unit vector), north"),
    ("path_q_e", "-", "line direction, east"),
    ("path_q_d", "-", "line direction, down"),
    ("path_c_n", "m", "orbit centre c (Alg. 6), north"),
    ("path_c_e", "m", "orbit centre, east"),
    ("path_c_d", "m", "orbit centre, down"),
    ("path_rho", "m", "orbit radius rho (> 0)"),
    ("path_lambda", "-", "orbit direction: +1 clockwise, -1 counter-clockwise"),
    ("true_pn", "m", "truth for mode_est: north position"),
    ("true_pe", "m", "truth: east position"),
    ("true_h", "m", "truth: altitude"),
    ("true_Va", "m/s", "truth: airspeed"),
    ("true_phi", "rad", "truth: roll"),
    ("true_theta", "rad", "truth: pitch"),
    ("true_chi", "rad", "truth: course"),
    ("true_p", "rad/s", "truth: roll rate"),
    ("true_q", "rad/s", "truth: pitch rate"),
    ("true_r", "rad/s", "truth: yaw rate"),
    ("true_Vg", "m/s", "truth: ground speed"),
]
OUTPUTS = [
    ("delta_e", "rad", "elevator"),
    ("delta_a", "rad", "aileron"),
    ("delta_r", "rad", "rudder"),
    ("delta_t", "-", "throttle, 0..1"),
    ("est_pn", "m", "state used by guidance: north"),
    ("est_pe", "m", "east"),
    ("est_h", "m", "altitude"),
    ("est_Va", "m/s", "airspeed"),
    ("est_phi", "rad", "roll"),
    ("est_theta", "rad", "pitch"),
    ("est_chi", "rad", "course"),
    ("est_p", "rad/s", "roll rate"),
    ("est_q", "rad/s", "pitch rate"),
    ("est_r", "rad/s", "yaw rate"),
    ("est_Vg", "m/s", "ground speed"),
    ("ref_h", "m", "altitude command after guidance"),
    ("ref_chi", "rad", "course command after guidance (wrapped)"),
    ("ref_phi", "rad", "roll command (course loop + feedforward)"),
    ("ref_theta", "rad", "pitch command (altitude loop or TECS)"),
]


# ---------------------------------------------------------------------------------------- design data
@dataclass
class Design:
    """Design parameters; gains are derived from the trim/transfer functions in `gains()`."""
    Va_trim: float = 25.0
    # successive loop closure (book 6.1)
    da_max: float = np.radians(45.0)
    e_phi_max: float = np.radians(30.0)     # roll error that saturates the aileron (sets kp_phi)
    zeta_phi: float = 0.9
    wn_chi: float = 0.6
    zeta_chi: float = 1.0
    phi_max: float = np.radians(45.0)
    de_max: float = np.radians(45.0)
    e_theta_max: float = np.radians(10.0)
    zeta_theta: float = 0.7
    wn_h: float = 0.4
    zeta_h: float = 0.9
    theta_max: float = np.radians(30.0)
    wn_V: float = 1.0
    zeta_V: float = 0.9
    dr_max: float = np.radians(45.0)
    # TECS (6.2)
    kp_E: float = 1.0e-4
    ki_E: float = 2.0e-5
    kp_B: float = 3.0e-4
    ki_B: float = 4.0e-5
    h_err_max: float = 15.0
    # estimator (Ch 8)
    lpf_gyro_hz: float = 20.0
    lpf_pres_hz: float = 2.0
    lpf_gps_alpha: float = 0.9               # ground speed LPF (8.14)
    gps_L_pos: float = 0.5                   # GPS fix correction gains (fixed-gain 8.9 smoother)
    gps_L_chi: float = 0.5
    ekf_q: float = 1.0e-6                    # attitude-model process noise (rad^2/s)
    ekf_r_accel: tuple = (0.5, 8.0, 0.5)    # accel x/y/z variance for the EKF ((m/s^2)^2); y is de-weighted
    #                                         because roll acceleration (v-dot) leaks into a_y and closes a loop
    ekf_gate: float = 3.84                  # chi-square gate (1 dof, 95%) on res^2/S per accel axis (8.7)
    # path following (Ch 10)
    chi_inf: float = np.radians(60.0)
    k_path: float = 0.02
    k_orbit: float = 2.0
    extra: dict = field(default_factory=dict)


def gains(d=None):
    from params import P0
    from trim import compute_trim
    from linearize import state_space_models, transfer_function_coeffs
    d = d or Design()
    P = P0
    x, dl, _ = compute_trim(P, d.Va_trim)
    tf = transfer_function_coeffs(P, x, dl)
    ss = state_space_models(P, x, dl)
    Alat, Blat = ss["A_lat"], ss["B_lat"]
    g, Va = P.gravity, d.Va_trim
    G = {}
    # roll loop (6.1-6.2): kp from actuator authority, kd from damping
    G["kp_phi"] = d.da_max / d.e_phi_max * np.sign(tf["a_phi2"])
    wn_phi = np.sqrt(abs(G["kp_phi"] * tf["a_phi2"]))
    G["kd_phi"] = (2 * d.zeta_phi * wn_phi - tf["a_phi1"]) / tf["a_phi2"]
    # course loop (6.5-6.6)
    G["kp_chi"] = 2 * d.zeta_chi * d.wn_chi * Va / g
    G["ki_chi"] = d.wn_chi ** 2 * Va / g
    # yaw damper: p_wo = wn_dr / 10, kr from zeta = 0.707 (6.1.1)
    Yv, Yr, Nv, Nr = Alat[0, 0], Alat[0, 2], Alat[2, 0], Alat[2, 2]
    Ydr, Ndr = Blat[0, 1], Blat[2, 1]
    wn_dr = np.sqrt(Yv * Nr - Yr * Nv)
    G["p_wo"] = wn_dr / 10.0
    a = (Nr * Ndr + Ydr * Nv) / Ndr ** 2
    G["kr"] = -a + np.sqrt(a * a - (Yv ** 2 + Nr ** 2 + 2 * Yr * Nv) / Ndr ** 2)
    # pitch loop (6.8-6.11)
    G["kp_theta"] = d.de_max / d.e_theta_max * np.sign(tf["a_theta3"])
    wn_theta = np.sqrt(tf["a_theta2"] + G["kp_theta"] * tf["a_theta3"])
    G["kd_theta"] = (2 * d.zeta_theta * wn_theta - tf["a_theta1"]) / tf["a_theta3"]
    K_theta_dc = G["kp_theta"] * tf["a_theta3"] / wn_theta ** 2
    # altitude from pitch (6.12-6.13)
    G["ki_h"] = d.wn_h ** 2 / (K_theta_dc * Va)
    G["kp_h"] = 2 * d.zeta_h * d.wn_h / (K_theta_dc * Va)
    # airspeed from throttle (6.14-6.15)
    G["ki_V"] = d.wn_V ** 2 / tf["a_V2"]
    G["kp_V"] = (2 * d.zeta_V * d.wn_V - tf["a_V1"]) / tf["a_V2"]
    G["delta_t_trim"] = dl[3]
    G["delta_e_trim"] = dl[0]
    G.update(wn_phi=wn_phi, wn_theta=wn_theta, K_theta_dc=K_theta_dc, wn_dr=wn_dr)
    G["mass"], G["g"], G["rho"] = P.mass, g, P.rho
    return G, d


# ------------------------------------------------------------------------------------------- the graph
def build(d=None):
    G, d = gains(d)
    g = Graph("uav_ctrl", TS)
    u = {name: g.inport(name) for name, _, _ in INPUTS}
    grav = G["g"]

    # ---------------------------------------------------------------- Ch 8 estimator
    with g.scope("est"):
        a_gyro = float(np.exp(-2 * np.pi * d.lpf_gyro_hz * TS))
        a_pres = float(np.exp(-2 * np.pi * d.lpf_pres_hz * TS))
        p = g.lpf(u["gyro_x"], a_gyro, name="p")                                    # (8.4)
        q = g.lpf(u["gyro_y"], a_gyro, name="q")                                    # (8.5)
        r = g.lpf(u["gyro_z"], a_gyro, name="r")                                    # (8.6)
        h = g.gain(g.lpf(u["static_pres"], a_pres, name="ps"), 1.0 / (G["rho"] * grav), name="h")   # (8.7)
        Va = g.sqrt(g.gain(g.lpf(u["diff_pres"], a_pres, name="pd"), 2.0 / G["rho"]), name="Va")    # (8.8)
        Vg = g.lpf(u["gps_Vg"], d.lpf_gps_alpha, name="Vg")                        # (8.14)
        with g.scope("ekf"):
            phi, theta = attitude_ekf(g, d, p, q, r, Va, u["accel_x"], u["accel_y"], u["accel_z"], grav)
        with g.scope("gps"):
            pn, pe, chi = gps_smoother(g, d, u, Vg, phi, grav)
    with g.scope("sel"):      # truth bypass (mode_est >= 0.5 -> true_*)
        m = u["mode_est"]
        S = {}
        for k, est in (("pn", pn), ("pe", pe), ("h", h), ("Va", Va), ("phi", phi), ("theta", theta),
                       ("chi", chi), ("p", p), ("q", q), ("r", r), ("Vg", Vg)):
            S[k] = g.switch(m, u["true_" + k], est, name=k)

    # ---------------------------------------------------------------- Ch 10 guidance
    with g.scope("guide"):
        chi_err_path, h_path, phi_ff = path_follow(g, d, u, S, grav)
        mg = u["mode_guide"]
        chi_err = g.switch(mg, chi_err_path, g.usub(u["cmd_chi"], S["chi"]), name="chi_err")
        h_c = g.switch(mg, h_path, u["cmd_h"], name="h_c")
        phi_ff = g.switch(mg, phi_ff, g.const(0.0), name="phi_ff")
        chi_c = g.uadd(S["chi"], chi_err, name="chi_c")

    # ---------------------------------------------------------------- Ch 6.1.1 lateral
    with g.scope("lat"):
        phi_pi = g.pi_limit(chi_err, G["kp_chi"], G["ki_chi"], -d.phi_max, d.phi_max, name="course_pi")
        phi_c = g.sat(phi_pi + phi_ff, -d.phi_max, d.phi_max, name="phi_c")
        da = G["kp_phi"] * (phi_c - S["phi"]) - G["kd_phi"] * S["p"]
        delta_a = g.sat(da, -d.da_max, d.da_max, name="delta_a")
        # washout yaw damper kr s/(s + p_wo), Tustin: (b1 z + b0)/(z + a0)
        pT = G["p_wo"] * TS
        b1 = 2 * G["kr"] / (2 + pT)
        delta_r = g.sat(g.tf1(S["r"], b1, -b1, (pT - 2) / (2 + pT), name="washout"),
                        -d.dr_max, d.dr_max, name="delta_r")

    # ---------------------------------------------------------------- Ch 6.1.2 / 6.2 longitudinal
    with g.scope("lon"):
        Va_c = u["cmd_Va"]
        # successive loop closure
        theta_slc = g.pi_limit(h_c - S["h"], G["kp_h"], G["ki_h"], -d.theta_max, d.theta_max, name="alt_pi")
        dt_slc = g.pi_limit(Va_c - S["Va"], G["kp_V"], G["ki_V"], 0.0, 1.0, init=G["delta_t_trim"],
                            init_output=True, name="Va_pi")
        # TECS: K_err = m/2 (Va_c^2 - Va^2), U_err = m g sat(h_c - h)
        K_err = (Va_c * Va_c - S["Va"] * S["Va"]) * (0.5 * G["mass"])
        U_err = g.sat(h_c - S["h"], -d.h_err_max, d.h_err_max, name="h_err_sat") * (G["mass"] * grav)
        dt_tecs = g.pi_limit(U_err + K_err, d.kp_E, d.ki_E, 0.0, 1.0, init=G["delta_t_trim"],
                             init_output=True, name="E_pi")
        theta_tecs = g.pi_limit(U_err - K_err, d.kp_B, d.ki_B, -d.theta_max, d.theta_max, name="B_pi")
        ml = u["mode_lon"]
        theta_c = g.switch(ml, theta_tecs, theta_slc, name="theta_c")
        delta_t = g.switch(ml, dt_tecs, dt_slc, name="delta_t")
        de = G["kp_theta"] * (theta_c - S["theta"]) - G["kd_theta"] * S["q"]
        delta_e = g.sat(de, -d.de_max, d.de_max, name="delta_e")

    outs = dict(delta_e=delta_e, delta_a=delta_a, delta_r=delta_r, delta_t=delta_t,
                est_pn=S["pn"], est_pe=S["pe"], est_h=S["h"], est_Va=S["Va"], est_phi=S["phi"],
                est_theta=S["theta"], est_chi=S["chi"], est_p=S["p"], est_q=S["q"], est_r=S["r"],
                est_Vg=S["Vg"], ref_h=h_c, ref_chi=chi_c, ref_phi=phi_c, ref_theta=theta_c)
    for name, _, _ in OUTPUTS:
        g.outport("o_" + name, outs[name])
    return g, G, d


def gps_smoother(g, d, u, Vg, phi, grav):
    """Fixed-gain version of the 8.9 GPS smoothing idea: between GPS fixes propagate
        chi_dot = g/Vg tan(phi)            (5.15, coordinated turn, chi ~ psi)
        pn_dot  = Vg cos(chi),  pe_dot = Vg sin(chi)
    and on each new fix (detected as a change of the held GPS sample) correct toward it:
        x <- x + L (y_gps - x).
    Plain low-pass filtering of 1 Hz fixes (8.11)-(8.13) lags by ~0.5 s, enough to drive the
    course loop into a limit cycle; this removes the lag without a full EKF."""
    Ts = TS
    pn_z, set_pn = g.state("pn_z")
    pe_z, set_pe = g.state("pe_z")
    chi_z, set_chi = g.state("chi_z")
    n_old, set_n_old = g.state("gps_n_z")
    e_old, set_e_old = g.state("gps_e_z")
    c_old, set_c_old = g.state("gps_chi_z")
    yn, ye, yc = u["gps_n"], u["gps_e"], u["gps_course"]
    set_n_old(yn)
    set_e_old(ye)
    set_c_old(yc)
    change = g.abs(yn - n_old) + g.abs(ye - e_old) + g.abs(yc - c_old)
    new_fix = g.switch(change, g.const(1.0), g.const(0.0), thresh=1e-6, name="new_fix")
    first = g.first_sample()
    # propagate
    Vg_s = g.maximum(Vg, g.const(5.0), name="Vg_safe")
    chi_dot = g.sin(phi) / g.cos(phi) / Vg_s * grav
    chi_p = g.uadd(chi_z, chi_dot * Ts, name="chi_pred")
    pn_p = pn_z + Vg * g.cos(chi_z) * Ts
    pe_p = pe_z + Vg * g.sin(chi_z) * Ts
    # correct on a new fix
    chi_c = g.uadd(chi_p, g.usub(yc, chi_p) * d.gps_L_chi, name="chi_corr")
    pn_c = pn_p + (yn - pn_p) * d.gps_L_pos
    pe_c = pe_p + (ye - pe_p) * d.gps_L_pos
    chi = g.switch(first, g.wrap(yc), g.switch(new_fix, chi_c, chi_p), name="chi")
    pn = g.switch(first, yn, g.switch(new_fix, pn_c, pn_p), name="pn")
    pe = g.switch(first, ye, g.switch(new_fix, pe_c, pe_p), name="pe")
    set_chi(chi)
    set_pn(pn)
    set_pe(pe)
    return pn, pe, chi


def path_follow(g, d, u, S, grav):
    """Algorithm 5 (line) and Algorithm 6 (orbit), written as wrapped course errors."""
    pn, pe, chi = S["pn"], S["pe"], S["chi"]
    two_over_pi = 2.0 / np.pi
    with g.scope("line"):
        qn, qe, qd = u["path_q_n"], u["path_q_e"], u["path_q_d"]
        chi_q = g.atan2(qe, qn, name="chi_q")
        epn = pn - u["path_r_n"]
        epe = pe - u["path_r_e"]
        sq, cq = g.sin(chi_q), g.cos(chi_q)
        e_py = cq * epe - sq * epn                                                    # (10.1)
        chi_err_line = g.usub(chi_q, chi) - g.atan(e_py * d.k_path) * (d.chi_inf * two_over_pi)
        # altitude (Alg. 5): n = q x k / |q x k| = (qe, -qn)/|q_ne|, s = e_p - (e_p . n) n
        qne = g.sqrt(qn * qn + qe * qe, name="qne")
        nn, ne = qe / qne, g.neg(qn) / qne
        dot = epn * nn + epe * ne
        sn, se = epn - dot * nn, epe - dot * ne
        h_line = g.neg(u["path_r_d"]) - g.sqrt(sn * sn + se * se) * (qd / qne)
    with g.scope("orbit"):
        cn_, ce_ = pn - u["path_c_n"], pe - u["path_c_e"]
        dist = g.sqrt(cn_ * cn_ + ce_ * ce_, name="dist")
        varphi = g.atan2(ce_, cn_, name="varphi")
        rho, lam = u["path_rho"], u["path_lambda"]
        approach = g.atan((dist - rho) / rho * d.k_orbit)
        chi_err_orbit = g.usub(varphi, chi) + lam * (approach + np.pi / 2)
        chi_err_orbit = g.wrap(chi_err_orbit, name="chi_err")
        h_orbit = g.neg(u["path_c_d"])
        # roll feedforward (10.18) with chi - psi ~ 0 (no heading estimate in this estimator)
        phi_ff = lam * g.atan(S["Vg"] * S["Vg"] / (rho * grav))
    pt = u["path_type"]
    chi_err = g.switch(pt, chi_err_orbit, g.wrap(chi_err_line), name="chi_err_path")
    h_c = g.switch(pt, h_orbit, h_line, name="h_path")
    phi_ff = g.switch(pt, phi_ff, g.const(0.0), name="phi_ff_path")
    return chi_err, h_c, phi_ff


def attitude_ekf(g, d, p, q, r, Va, ax, ay, az, grav):
    """Section 8.8: continuous-discrete EKF on x = (phi, theta), gyro-driven propagation, sequential
    scalar accelerometer updates. P is symmetric: stored as P11, P12, P22."""
    Ts = TS
    phi0, set_phi = g.state("phi_z")
    th0, set_th = g.state("theta_z")
    P11, set_P11 = g.state("P11_z")
    P12, set_P12 = g.state("P12_z")
    P22, set_P22 = g.state("P22_z")
    first = g.first_sample()
    # initialise from the accelerometers on the first sample (8.9)-(8.10)
    phi_acc = g.atan2(g.neg(ay), g.neg(az), name="phi_acc0")
    th_acc = g.asin(g.sat(ax / grav, -1.0, 1.0), name="theta_acc0")
    P0v = g.const(np.radians(10.0) ** 2)
    phi = g.switch(first, phi_acc, phi0, name="phi_k")
    th = g.switch(first, th_acc, th0, name="theta_k")
    P11 = g.switch(first, P0v, P11, name="P11_k")
    P12 = g.switch(first, g.const(0.0), P12, name="P12_k")
    P22 = g.switch(first, P0v, P22, name="P22_k")

    with g.scope("prop"):
        sp, cp = g.sin(phi), g.cos(phi)
        st, ct = g.sin(th), g.cos(th)
        tt = st / ct
        f1 = p + (q * sp + r * cp) * tt
        f2 = q * cp - r * sp
        A11 = (q * cp - r * sp) * tt
        A12 = (q * sp + r * cp) / (ct * ct)
        A21 = g.neg(q * sp + r * cp)
        sg2 = (0.13 * np.pi / 180.0) ** 2                       # gyro noise (App H.1) -> G Qu G^T
        P11n = P11 + ((A11 * P11 + A12 * P12) * 2.0 + (tt * tt + 1.0) * sg2 + d.ekf_q) * Ts
        P12n = P12 + (A11 * P12 + A12 * P22 + A21 * P11) * Ts
        P22n = P22 + (A21 * P12 * 2.0 + (sg2 + d.ekf_q)) * Ts
        phi_m = phi + f1 * Ts
        th_m = th + f2 * Ts
    with g.scope("meas"):
        sp, cp = g.sin(phi_m), g.cos(phi_m)
        st, ct = g.sin(th_m), g.cos(th_m)
        qV, pV, rV = q * Va, p * Va, r * Va
        # h(x) and C = dh/dx at the propagated state (8.8)
        hx = (qV + grav) * st
        hy = rV * ct - pV * st - sp * ct * grav
        hz = g.neg(qV * ct) - cp * ct * grav
        rows = [
            ("x", ax, hx, None, (qV + grav) * ct),
            ("y", ay, hy, g.neg(cp * ct * grav), g.neg(rV * st) - pV * ct + sp * st * grav),
            ("z", az, hz, sp * ct * grav, (qV + cp * grav) * st),
        ]
        xp, xt = phi_m, th_m
        p11, p12, p22 = P11n, P12n, P22n
        for (ax_name, y, hval, C1, C2), R_i in zip(rows, d.ekf_r_accel):
            with g.scope(ax_name):
                # sequential update, linearised at the propagated state:
                # res = y - h(x-) - C (x_i - x-)
                pred = hval + C2 * (xt - th_m) if C1 is None else hval + C1 * (xp - phi_m) + C2 * (xt - th_m)
                res = y - pred
                if C1 is None:
                    m1, m2 = p12 * C2, p22 * C2
                    S_ = m2 * C2 + R_i
                else:
                    m1, m2 = p11 * C1 + p12 * C2, p12 * C1 + p22 * C2
                    S_ = m1 * C1 + m2 * C2 + R_i
                K1, K2 = m1 / S_, m2 / S_
                # measurement gating (8.7): skip this axis when res^2 / S exceeds the gate
                gate_ok = g.sub(g.const(d.ekf_gate), res * res / S_, name="gate")
                K1 = g.switch(gate_ok, K1, g.const(0.0), thresh=0.0, name="K1")
                K2 = g.switch(gate_ok, K2, g.const(0.0), thresh=0.0, name="K2")
                xp = xp + K1 * res
                xt = xt + K2 * res
                p11 = p11 - K1 * m1
                p12 = p12 - K1 * m2
                p22 = p22 - K2 * m2
        phi_out = g.wrap(xp, name="phi")
        th_out = g.sat(xt, -np.pi / 2 + 0.01, np.pi / 2 - 0.01, name="theta")
    set_phi(phi_out)
    set_th(th_out)
    set_P11(p11)
    set_P12(p12)
    set_P22(p22)
    return phi_out, th_out


if __name__ == "__main__":
    g, G, d = build()
    kinds = {}
    for b in g.blocks:
        kinds[b.kind] = kinds.get(b.kind, 0) + 1
    print(f"{len(g.blocks)} blocks:", dict(sorted(kinds.items())))
    for k, v in G.items():
        print(f"  {k:14s} = {v: .5g}")
