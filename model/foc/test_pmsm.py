"""Physics checks of pmsm.py / sensors.py against closed forms. Run: python3 -m pytest test_pmsm.py"""
import math

import numpy as np

from params import MotorParams, SensorParams, TS
from pmsm import Pmsm, clarke, park, inv_park, inv_clarke, line_to_neutral
from sensors import Sensors

P = MotorParams()


def _hold_duties(vd, vq, th, vdc):
    al, be = inv_park(vd, vq, th)
    v = inv_clarke(al, be)
    return [0.5 + x / vdc for x in v]


def test_transform_roundtrip_and_convention():
    for ia, ib in [(1.0, -0.3), (-2.0, 0.7)]:
        al, be = clarke(ia, ib)
        d, q = park(al, be, 0.7)
        a2, b2 = inv_park(d, q, 0.7)
        assert abs(a2 - al) < 1e-12 and abs(b2 - be) < 1e-12
        x = inv_clarke(al, be)
        assert abs(x[0] - ia) < 1e-12 and abs(x[1] - ib) < 1e-12 and abs(sum(x)) < 1e-12


def test_common_mode_has_no_effect():
    a = line_to_neutral([0.6, 0.5, 0.4], 24.0)
    b = line_to_neutral([0.7, 0.6, 0.5], 24.0)
    assert np.allclose(a, b) and abs(sum(a)) < 1e-12


def test_steady_state_electrical_and_torque():
    # Rotor forced to a fixed electrical speed (huge inertia); apply vd=0, vq so that the currents settle.
    m = Pmsm(MotorParams(J=1e6))
    we = 1000.0
    m.x[2] = we / P.pp
    # target id=0, iq=3 A: vd = -we Lq iq, vq = Rs iq + we psi
    iq = 3.0
    vd, vq = -we * P.Lq * iq, P.Rs * iq + we * P.psi
    for k in range(4000):
        th = m.theta_e
        m.step(_hold_duties(vd, vq, th + we * TS / 2, 24.0), 24.0)
        m.x[2] = we / P.pp                     # keep speed fixed (tiny drift removed)
    assert abs(m.x[0]) < 0.05 and abs(m.x[1] - iq) < 0.05
    assert abs(m.torque() - 1.5 * P.pp * P.psi * iq) < 2e-3


def test_backemf_open_circuit():
    # Duties 1/2 (zero voltage, shorted terminals) at speed: current settles to the short-circuit values.
    m = Pmsm(MotorParams(J=1e6))
    we = 600.0
    m.x[2] = we / P.pp
    for _ in range(4000):
        m.step([0.5] * 3, 24.0)
        m.x[2] = we / P.pp
    # id, iq from the dq steady state with v = 0
    den = P.Rs**2 + (we * P.Ld) * (we * P.Lq)
    iq_ss = -P.Rs * we * P.psi / den
    id_ss = -we**2 * P.Lq * P.psi / den
    assert abs(m.x[0] - id_ss) < 0.02 and abs(m.x[1] - iq_ss) < 0.02


def test_no_load_speed_and_back_emf():
    # Apply vq with vd=0, no load, B small: speed settles where vq = Rs iq + we psi (iq = friction/Kt).
    m = Pmsm(MotorParams(B=0.0, Tc=0.0))
    vq = 6.0
    for _ in range(int(0.6 / TS)):
        # voltage in the rotating frame, held constant by recomputing duties from the true angle
        m.step(_hold_duties(0.0, vq, m.theta_e + P.pp * m.x[2] * TS / 2, 24.0), 24.0)
    we = P.pp * m.x[2]
    assert abs(we * P.psi - vq) < 0.02 * vq           # back-EMF = we psi balances vq
    assert abs(m.x[1]) < 0.05                         # no torque -> no iq


def test_energy_balance():
    # Electrical input power = copper loss + d/dt(magnetic energy) + mechanical power (+ friction loss).
    m = Pmsm(MotorParams(Tc=0.0))
    vdc, E_in, E_cu, E_fr = 24.0, 0.0, 0.0, 0.0
    W0 = 0.5 * P.J * m.x[2] ** 2
    for _ in range(int(0.1 / TS)):
        th = m.theta_e
        d = _hold_duties(0.0, 5.0, th, vdc)
        vd, vq = 0.0, 5.0                                   # duties encode vd, vq without clipping
        x0 = m.x.copy()
        m.step(d, vdc)
        idm, iqm = 0.5 * (x0[0] + m.x[0]), 0.5 * (x0[1] + m.x[1])
        E_in += 1.5 * (vd * idm + vq * iqm) * TS
        E_cu += 1.5 * P.Rs * (idm**2 + iqm**2) * TS
        E_fr += P.B * (0.5 * (x0[2] + m.x[2])) ** 2 * TS
    W = 0.5 * P.J * m.x[2] ** 2 - W0
    Wm = 0.5 * 1.5 * (P.Ld * m.x[0] ** 2 + P.Lq * m.x[1] ** 2)
    assert abs(E_in - (E_cu + E_fr + W + Wm)) < 0.02 * E_in


def test_encoder_q31():
    m = Pmsm()
    s = Sensors(m, SensorParams())
    assert s.encoder_q31() == 0
    m.x[3] = 2 * math.pi / 4096 * 100.5               # 100 counts -> 400 electrical counts of 2^20
    assert s.encoder_q31() == 400 * 2**20 - 2**32 * (1 if 400 * 2**20 >= 2**31 else 0)
    m.x[3] = math.pi / P.pp / 1.0 * 1.0001            # just past 180 deg electrical wraps negative
    assert s.encoder_q31() < 0
    m.x[3] = -1e-9                                    # floor() -> count -1 -> 4 electrical counts below 0
    assert s.encoder_q31() == -4 * 2**20


def test_sensor_float32_and_clip():
    m = Pmsm(); m.x[0], m.x[1] = 100.0, 0.0
    d = Sensors(m, SensorParams(i_fs=40.0)).measure(24.0)
    assert abs(d["ia"]) == 40.0 and d["vdc"] == 24.0
    assert np.float32(d["ia"]) == d["ia"]
