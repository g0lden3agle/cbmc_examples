"""Sanity checks for frames.py against the explicit formulas in chapter 2.
Run:  python3 test_frames.py
"""
import numpy as np
from frames import *

rng = np.random.default_rng(0)


def explicit_2_4(phi, theta, psi):
    cp, sp = np.cos(phi), np.sin(phi)
    ct, st = np.cos(theta), np.sin(theta)
    cy, sy = np.cos(psi), np.sin(psi)
    return np.array([
        [ct * cy,                 ct * sy,                 -st],
        [sp * st * cy - cp * sy,  sp * st * sy + cp * cy,  sp * ct],
        [cp * st * cy + sp * sy,  cp * st * sy - sp * cy,  cp * ct]])


for _ in range(100):
    phi, theta, psi = rng.uniform(-3, 3, 3)
    theta = np.clip(theta, -1.5, 1.5)
    R = R_v_to_b(phi, theta, psi)
    assert np.allclose(R, explicit_2_4(phi, theta, psi)), "eq 2.4 mismatch"
    assert np.allclose(R @ R.T, np.eye(3)), "P.1 orthogonality"
    assert np.isclose(np.linalg.det(R), 1.0), "P.3 det = 1"

    # eq 2.6 <-> 2.7 round trip
    Va, alpha, beta = rng.uniform(5, 30), rng.uniform(-.4, .4), rng.uniform(-.4, .4)
    ur, vr, wr = airspeed_body(Va, alpha, beta)
    V2, a2, b2 = airspeed_angles([ur, vr, wr], [0, 0, 0])
    assert np.allclose([Va, alpha, beta], [V2, a2, b2])

    # body->wind frame turns airspeed into (Va,0,0)
    assert np.allclose(R_b_to_w(alpha, beta) @ [ur, vr, wr], [Va, 0, 0])

# yaw 90 deg: nose should point East.  Body x axis expressed in NED = first row of R_v_to_b... i.e.
# column of R_b_to_v
nose_ned = R_b_to_v(0, 0, np.pi / 2) @ [1, 0, 0]
assert np.allclose(nose_ned, [0, 1, 0]), nose_ned
# pitch up 90 deg: nose points up (-z in NED)
assert np.allclose(R_b_to_v(0, np.pi / 2, 0) @ [1, 0, 0], [0, 0, -1])
# roll right 90 deg: right wing (body y) points down (+z in NED)
assert np.allclose(R_b_to_v(np.pi / 2, 0, 0) @ [0, 1, 0], [0, 0, 1])

# wind triangle eq 2.8, no sideslip, level, no vertical wind
Va, psi, wn, we = 20.0, np.radians(30), -5.0, 3.0
Vg_vec = Va * np.array([np.cos(psi), np.sin(psi), 0]) + [wn, we, 0]
chi = np.arctan2(Vg_vec[1], Vg_vec[0])
psi_from_2_10 = chi - np.arcsin(np.array([wn, we]) @ np.array([-np.sin(chi), np.cos(chi)]) / Va)
assert np.isclose(psi, psi_from_2_10), (psi, psi_from_2_10)

print("all chapter 2 checks passed")
