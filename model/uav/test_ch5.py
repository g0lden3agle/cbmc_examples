"""Chapter 5 design-project checks (5.1-5.5), automated.  Run:  python3 test_ch5.py"""
import numpy as np
from scipy.linalg import expm
from params import P0
from tools import euler_to_quat
from dynamics import Mav, f_euler
from trim import compute_trim
from linearize import (state_space_models, transfer_function_coeffs, mode_report,
                       LON_X, LAT_X)

np.set_printoptions(precision=4, suppress=True, linewidth=120)
Va_star = 25.0


def quat_state(x12):
    return np.concatenate([x12[:6], euler_to_quat(*x12[6:9]), x12[9:12]])


# ---- 5.1 trim ------------------------------------------------------------------
cases = {"level": dict(gamma=0.0), "climb 5 deg": dict(gamma=np.radians(5)),
         "turn R=150 m": dict(gamma=0.0, R=150.0)}
trims = {}
for name, kw in cases.items():
    x, d, info = compute_trim(P0, Va_star, **kw)
    trims[name] = (x, d)
    print(f"5.1 trim [{name}]: alpha={np.degrees(info['alpha']):.2f} deg  theta={np.degrees(x[7]):.2f} deg  "
          f"phi={np.degrees(x[6]):.2f} deg  de={d[0]:.4f} da={d[1]:.4f} dr={d[2]:.4f} dt={d[3]:.4f}  resid={info['residual']:.1e}")
    assert info["residual"] < 1e-8 and 0 < d[3] < 1
    if name == "level":
        # not exactly symmetric: propeller reaction torque (-Qp in Mx) needs a little da/dr to cancel
        assert abs(x[6]) < np.radians(0.5) and abs(info["beta"]) < np.radians(0.5), "level trim ~symmetric"
    if name == "climb 5 deg":
        # full h_dot (eq 3.14): trim has small phi/beta from prop torque, so keep the v and phi terms
        u, v, w, phi, th = x[3], x[4], x[5], x[6], x[7]
        hdot = u * np.sin(th) - v * np.sin(phi) * np.cos(th) - w * np.cos(phi) * np.cos(th)
        assert np.isclose(hdot, Va_star * np.sin(np.radians(5)), atol=1e-6)

# hold trim in the (quaternion) simulator
x_tr, d_tr = trims["level"]
m = Mav(P0, quat_state(x_tr))
x_start = m.x.copy()
for _ in range(1000):                     # 10 s at 100 Hz
    m.step(d_tr, 0.01)
drift = np.abs(m.x[3:] - x_start[3:]).max()
print(f"5.1 hold level trim 10 s: max |state drift| (excluding position) = {drift:.2e}, "
      f"altitude change = {(-m.x[2] + x_start[2]):.2e} m")
assert drift < 1e-6

# ---- 5.3 state-space + 5.2 transfer-function coefficients ----------------------------
x_tr, d_tr = trims["level"]
ss = state_space_models(P0, x_tr, d_tr)
Alon, Blon, Alat, Blat = ss["A_lon"], ss["B_lon"], ss["A_lat"], ss["B_lat"]
tf = transfer_function_coeffs(P0, x_tr, d_tr)
print("5.2 transfer-function coefficients:", {k: round(float(v), 4) for k, v in tf.items()})

# numerical Jacobian entries vs the book's analytic coefficients
Va = tf["Va"]
k = 0.5 * P0.rho * Va**2 * P0.S_wing
M_q_book = P0.rho * Va * P0.S_wing * P0.c**2 * P0.C_m_q / (4 * P0.Jy)              # Table 5.2
M_de_book = P0.rho * Va**2 * P0.S_wing * P0.c * P0.C_m_delta_e / (2 * P0.Jy)
C_p_p = P0.G3 * P0.C_ell_p + P0.G4 * P0.C_n_p
C_p_da = P0.G3 * P0.C_ell_delta_a + P0.G4 * P0.C_n_delta_a
L_p_book = P0.G1 * x_tr[10] + P0.rho * Va * P0.S_wing * P0.b**2 / 4 * C_p_p        # Table 5.1
L_da_book = P0.rho * Va**2 * P0.S_wing * P0.b / 2 * C_p_da
print(f"    M_q: numeric {Alon[2,2]:.4f} vs book {M_q_book:.4f}   M_de: {Blon[2,0]:.4f} vs {M_de_book:.4f}")
print(f"    L_p: numeric {Alat[1,1]:.4f} vs book {L_p_book:.4f}   L_da: {Blat[1,0]:.4f} vs {L_da_book:.4f}")
assert np.isclose(Alon[2, 2], M_q_book, rtol=1e-3) and np.isclose(Blon[2, 0], M_de_book, rtol=1e-3)
assert np.isclose(Alat[1, 1], L_p_book, rtol=1e-3) and np.isclose(Blat[1, 0], L_da_book, rtol=1e-3)
assert np.isclose(tf["a_theta3"], -Blon[2, 0] * -1, rtol=1e-3)           # a_theta3 = M_de
assert np.isclose(tf["a_phi2"], Blat[1, 0], rtol=1e-3)                   # a_phi2 = L_da
assert np.isclose(tf["a_V3"], 9.81 * np.cos(x_tr[7] - tf["alpha"]))

# ---- 5.4/5.5 eigenvalues / modes -------------------------------------------------------
mr = mode_report(Alon, Alat)
print("5.4 eig(A_lon):", np.sort_complex(mr["eig_lon"]))
print("    short-period approx:", mr["short_period_approx"])
print("5.5 eig(A_lat):", np.sort_complex(mr["eig_lat"]))
print(f"    roll approx {mr['roll_approx']:.3f}, spiral approx (book, sign only) {mr['spiral_approx']:.4f}, "
      f"spiral approx (-c4/c3) {mr['spiral_charpoly']:.4f}, dutch-roll approx {mr['dutch_roll_approx']}")
ev = mr["eig_lon"]
assert (abs(ev) < 1e-6).sum() == 1 and (abs(ev.imag) > 1e-6).sum() == 4, "A_lon: one zero eig + two complex pairs"
ev = mr["eig_lat"]
real = np.sort(ev[abs(ev.imag) < 1e-9].real)
assert (abs(ev.imag) > 1e-6).sum() == 2 and np.isclose(real, 0, atol=1e-8).sum() == 1
assert len(real) == 3 and np.isclose(real, 0, atol=1e-8).sum() == 1, "A_lat: 0 (psi), roll, spiral, + dutch-roll pair"
slow = sorted(real, key=abs)[1]   # [0] is the psi integrator at 0
roll = min(real)
print(f"    modes: roll={roll:.3f}, spiral={slow:+.4f} ({'unstable' if slow > 0 else 'stable'} -- sign depends on the lateral coefficients in Appendix E), "
      f"dutch roll = {[c for c in ev if c.imag > 0][0]:.3f}")
assert np.sign(mr["spiral_approx"]) == np.sign(slow), "book spiral approx (5.53-5.54) should get the sign right"
assert np.isclose(mr["spiral_charpoly"], slow, rtol=0.05), "-c4/c3 spiral estimate vs true eigenvalue"

# ---- the real test: linear model vs nonlinear simulator, small elevator step --------------
def compare(label, A, B, idx_x, du, dnames, state_pick, T=3.0, amp=None):
    m = Mav(P0, quat_state(x_tr))
    t_grid = np.arange(0, T, 0.01)
    xbar = np.zeros(len(idx_x))
    # exact ZOH discretization of the linear model via augmented matrix exponential
    M = np.zeros((A.shape[0] + B.shape[1],) * 2)
    M[:A.shape[0], :A.shape[0]] = A
    M[:A.shape[0], A.shape[0]:] = B
    E = expm(M * 0.01)
    Ad, Bd = E[:A.shape[0], :A.shape[0]], E[:A.shape[0], A.shape[0]:]
    lin_hist, nl_hist = [], []
    dstar = np.array(d_tr)
    for _ in t_grid:
        xbar = Ad @ xbar + Bd @ du
        d = dstar.copy()
        for j, dn in enumerate(dnames):
            d[dn] += du[j]
        m.step(d, 0.01)
        phi, theta, psi = m.euler()
        full = np.array([m.x[0], m.x[1], -m.x[2], m.x[3], m.x[4], m.x[5], phi, theta, psi, m.x[10], m.x[11], m.x[12]])
        xstar_h = np.array(x_tr).copy(); xstar_h[2] = -xstar_h[2]
        nl = (full - xstar_h)[idx_x]
        lin_hist.append(xbar.copy()); nl_hist.append(nl.copy())
    lin_hist, nl_hist = np.array(lin_hist), np.array(nl_hist)
    for name, i in state_pick.items():
        e = np.abs(lin_hist[:, i] - nl_hist[:, i]).max()
        s = np.abs(nl_hist[:, i]).max()
        print(f"    {label}: {name:6s} peak response {s:.4f}, max |linear-nonlinear| = {e:.4f} ({100*e/s:.1f}%)")
        assert e / s < 0.08, f"{label} {name} linear model disagrees with nonlinear sim"


print("5.4 elevator step +0.01 rad (3 s):")
compare("lon", Alon, Blon, LON_X, np.array([0.01, 0.0]), [0, 3], dict(q=2, theta=3, w=1, u=0))
print("5.5 aileron step +0.01 rad and rudder step +0.01 rad (3 s):")
compare("lat/ail", Alat, Blat, LAT_X, np.array([0.01, 0.0]), [1, 2], dict(p=1, r=2, phi=3, v=0))
compare("lat/rud", Alat, Blat, LAT_X, np.array([0.0, 0.01]), [1, 2], dict(p=1, r=2, phi=3, v=0))
print("ALL CH5 CHECKS PASSED")
