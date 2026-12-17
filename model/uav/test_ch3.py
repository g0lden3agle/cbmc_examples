"""Chapter 3 design-project checks (3.1-3.3), automated.  Run:  python3 test_ch3.py"""
import numpy as np
from dataclasses import replace
from params import P0
from tools import *
from dynamics import Mav, make_state, rigid_body_quat, rk4_step

rng = np.random.default_rng(1)

# ---- attitude machinery -------------------------------------------------------
for _ in range(200):
    phi, psi = rng.uniform(-3, 3, 2)
    theta = rng.uniform(-1.4, 1.4)
    e = euler_to_quat(phi, theta, psi)
    assert np.isclose(np.linalg.norm(e), 1)
    assert np.allclose(quat_to_euler(e), (phi, theta, psi))
    assert np.allclose(R_v_to_b_quat(e), R_v_to_b_euler(phi, theta, psi)), "quat vs eq (2.4)"
    # gravity expression of ch. 4, quaternion form == Euler form
    e0, ex, ey, ez = e
    g_q = np.array([2 * (ex * ez - ey * e0), 2 * (ey * ez + ex * e0), ez**2 + e0**2 - ex**2 - ey**2])
    g_e = np.array([-np.sin(theta), np.cos(theta) * np.sin(phi), np.cos(theta) * np.cos(phi)])
    assert np.allclose(g_q, g_e)
    # quaternion kinematics reproduce the Euler-angle rate equations (3.15)
    pqr = rng.uniform(-1, 1, 3)
    h = 1e-6
    ang_rates = euler_rates(phi, theta, pqr)
    e_fd = (euler_to_quat(phi + h * ang_rates[0], theta + h * ang_rates[1], psi + h * ang_rates[2])
            - euler_to_quat(phi - h * ang_rates[0], theta - h * ang_rates[1], psi - h * ang_rates[2])) / (2 * h)
    # quaternion sign is unique here since both are continuous branches near e
    assert np.allclose(e_fd, quat_dot(e, pqr), atol=1e-6), "quat_dot vs euler rates"
print("3.0 attitude conversions + quaternion kinematics: OK")


# ---- 3.2: one force / moment at a time ----------------------------------------
def run(fm, T=1.0, P=P0, **init):
    m = Mav(P, make_state(pd=0.0, u=0.0, **init), dt_max=0.001)
    m.step_fm(np.array(fm, float), T)
    return m.x


T = 1.0
m_ = P0.mass
x = run([m_ * 2, 0, 0, 0, 0, 0])
assert np.isclose(x[3], 2 * T) and np.isclose(x[0], 0.5 * 2 * T**2), "fx -> u, pn"
x = run([0, m_ * 2, 0, 0, 0, 0])
assert np.isclose(x[4], 2 * T) and np.isclose(x[1], 0.5 * 2 * T**2), "fy -> v, pe"
x = run([0, 0, m_ * 2, 0, 0, 0])
assert np.isclose(x[5], 2 * T) and np.isclose(x[2], 0.5 * 2 * T**2), "fz -> w, pd (down)"
print("3.2 forces fx/fy/fz each accelerate u/v/w and move N/E/Down correctly: OK")

h = 1e-3
x = run([0, 0, 0, 1.0, 0, 0], T=h)
print(f"    Mx=1 for 1 ms: pdot={x[10]/h:.4f} (G3={P0.G3:.4f}),  rdot={x[12]/h:.4f} (G4={P0.G4:.4f}) <- Jxz coupling")
assert np.isclose(x[10] / h, P0.G3, rtol=1e-3) and np.isclose(x[12] / h, P0.G4, rtol=1e-3)
x = run([0, 0, 0, 0, 1.0, 0], T=h)
assert np.isclose(x[11] / h, 1 / P0.Jy, rtol=1e-3) and abs(x[10]) < 1e-9 and abs(x[12]) < 1e-9
x = run([0, 0, 0, 0, 0, 1.0], T=h)
assert np.isclose(x[12] / h, P0.G8, rtol=1e-3) and np.isclose(x[10] / h, P0.G4, rtol=1e-3)
print("3.2 moments Mx/My/Mz -> p/q/r (with Gamma coupling): OK")

# ---- 3.3: Jxz coupling test ----------------------------------------------------
P_nojxz = replace(P0, Jxz=0.0)
x0 = run([0, 0, 0, 0.5, 0, 0], T=2.0, P=P_nojxz)
x1 = run([0, 0, 0, 0.5, 0, 0], T=2.0, P=P0)
print(f"3.3 Mx only, 2 s:  Jxz=0 -> r={x0[12]:.2e} (no coupling);  Jxz={P0.Jxz} -> r={x1[12]:.4f} (coupled)")
assert abs(x0[12]) < 1e-9 and abs(x1[12]) > 1e-3
x0 = run([0, 0, 0, 0.5, 0.2, 0], T=2.0, P=P_nojxz)
print(f"    Mx & My, Jxz=0 -> r={x0[12]:.2e}  (note: nonzero only through (Jx-Jy)pq gyroscopic term)")

# ---- invariants: torque-free rigid body conserves |h| and kinetic energy --------
x = make_state(pd=0.0, u=0.0, theta=0.3, phi=-0.5, psi=1.0, p=2.0, q=-1.0, r=1.5)
Jm = P0.J


def invariants(x):
    w = x[10:13]
    return np.linalg.norm(R_b_to_v_quat(x[6:10]) @ (Jm @ w)), 0.5 * w @ Jm @ w


I0 = np.array(invariants(x))
fm0 = np.zeros(6)
for _ in range(10000):
    x = rk4_step(lambda s: rigid_body_quat(P0, s, fm0), x, 1e-3)
    x[6:10] /= np.linalg.norm(x[6:10])
I1 = np.array(invariants(x))
print(f"3.x torque-free tumble 10 s: |h| {I0[0]:.6f}->{I1[0]:.6f}, KE {I0[1]:.6f}->{I1[1]:.6f}")
assert np.allclose(I0, I1, rtol=1e-6), "angular momentum / energy not conserved: Gamma formulation wrong"
print("ALL CH3 CHECKS PASSED")
