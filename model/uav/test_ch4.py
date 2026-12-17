"""Chapter 4 design-project checks (4.1-4.3), automated.  Run:  python3 test_ch4.py"""
import numpy as np
from params import P0
from tools import R_v_to_b_euler, euler_to_quat
from aero import *
from dynamics import Mav, make_state
from wind import DrydenGust

I3 = np.eye(3)
uvw0 = np.array([25.0, 0, 0])
d0 = np.array([0, 0, 0, 0.5])


def fm(uvw=uvw0, pqr=(0, 0, 0), R=I3, delta=d0, wind=(0, 0, 0), gust=(0, 0, 0)):
    return forces_moments(P0, uvw, pqr, R, delta, wind, gust)


# ---- airdata and wind ----------------------------------------------------------
Va, al, be, _ = airdata(uvw0, I3, (0, 0, 0), (0, 0, 0))
assert np.isclose(Va, 25) and al == 0 and be == 0
Va, al, be, _ = airdata(uvw0, I3, (-5, 0, 0), (0, 0, 0))   # headwind (wind toward south, flying north)
assert np.isclose(Va, 30), "headwind raises airspeed"
R90 = R_v_to_b_euler(0, 0, np.pi / 2)                         # heading east
Va, al, be, _ = airdata(uvw0, R90, (0, 5, 0), (0, 0, 0))     # wind blowing east = tailwind
assert np.isclose(Va, 20), "tailwind lowers airspeed"
Va, al, be, _ = airdata(uvw0, I3, (0, 5, 0), (0, 0, 0))      # crosswind from the west... toward east
assert be < 0 and np.isclose(Va, np.hypot(25, 5)), "wind toward east, flying north -> negative sideslip"
Va, al, be, _ = airdata(uvw0, I3, (0, 0, 0), (0, 0, 3))      # downward gust in body z
assert al < 0, "downward air-motion lowers (reduces) alpha; gust w_wg=+3 means air moves down"
print("4.0 airdata / wind triangle: OK")

# ---- lift model --------------------------------------------------------------------
a = np.linspace(-np.pi / 2, np.pi / 2, 4001)
CL = np.array([C_L(P0, x) for x in a])
i_small = np.argmin(abs(a - 0.1))
assert np.isclose(CL[i_small], P0.C_L_0 + P0.C_L_alpha * a[i_small], rtol=0.02), "linear region"
assert abs(a[CL.argmax()] - P0.alpha0) < 0.15, "lift should peak near the blend cutoff alpha0"
assert CL[np.argmin(abs(a - 1.2))] < 0.6 * CL.max(), "post-stall: lift must fall toward the flat-plate value"
print(f"4.2 lift curve: CL(0.1)={CL[i_small]:.3f}, peak CL={CL.max():.2f} at alpha={np.degrees(a[CL.argmax()]):.0f} deg: OK")

# ---- control-surface signs (sec. 4.2.4) ---------------------------------------------
base = fm(delta=[0, 0, 0, 0.5])[0]
pos_de = fm(delta=[0.1, 0, 0, 0.5])[0]
assert pos_de[4] < base[4], "+delta_e -> nose-down (negative) pitching moment"
pos_da = fm(delta=[0, 0.1, 0, 0.5])[0]
assert pos_da[3] > base[3], "+delta_a -> positive roll moment"
pos_dr = fm(delta=[0, 0, 0.1, 0.5])[0]
assert pos_dr[5] < base[5], "+delta_r -> negative yaw moment"
sid = fm(uvw=[25, 3, 0])[0]
assert sid[1] < 0 and sid[3] < 0 and sid[5] > 0, "positive sideslip: -Fy, -L (dihedral), +N (weathercock)"
pr = fm(pqr=(0, 1.0, 0))[0]
assert pr[4] < base[4], "pitch damping"
print("4.3 control surface / stability-derivative signs: OK")

# ---- propulsion ----------------------------------------------------------------------
T0, Q0, W0 = motor_thrust_torque(P0, 0.0, 1.0)
T1, Q1, W1 = motor_thrust_torque(P0, 25.0, 1.0)
T2, _, _ = motor_thrust_torque(P0, 25.0, 0.5)
assert T0 > T1 > 0 > -1 and T1 > T2, "thrust falls with airspeed, rises with throttle"
print(f"4.3 prop @ full throttle: static T={T0:.1f} N ({W0*30/np.pi:.0f} rpm); T(25 m/s)={T1:.1f} N; half throttle T(25)={T2:.1f} N")

# ---- Dryden gust statistics ---------------------------------------------------------------
Ts, N = 0.05, 60000
g = DrydenGust(Ts, Va0=25.0, intensity="low_light", seed=3)
samples = np.array([g.update() for _ in range(N)])[2000:]
sd = samples.std(axis=0)
print(f"4.4 Dryden std (u,v,w) = {np.round(sd, 3)}  target (1.06, 1.06, 0.70)")
assert np.allclose(sd, [1.06, 1.06, 0.7], rtol=0.15)
# same intensity with a 5x smaller sample time must give the same std (Ts-independent)
g2 = DrydenGust(0.01, Va0=25.0, intensity="low_light", seed=4)
s2 = np.array([g2.update() for _ in range(150000)])[5000:].std(axis=0)
assert np.allclose(s2, sd, rtol=0.2), (s2, sd)

# ---- 4.3: flying with steady wind changes the response ---------------------------------------
for wind in [(0, 0, 0), (0, 10.0, 0)]:
    m = Mav(P0, make_state(u=25.0, theta=0.05), dt_max=0.005)
    for _ in range(300):
        m.step([-0.1, 0, 0, 0.5], 0.01, wind_ned=wind)
    ts = m.true_state([-0.1, 0, 0, 0.5], wind_ned=wind)
    print(f"4.3 wind={wind}: after 3 s  Va={ts['Va']:.2f}  Vg={ts['Vg']:.2f}  beta={np.degrees(ts['beta']):.1f} deg  chi={np.degrees(ts['chi']):.1f} deg  psi={np.degrees(ts['psi']):.1f} deg")
print("ALL CH4 CHECKS PASSED")
