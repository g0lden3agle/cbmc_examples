"""Chapter 7 sensor models with Appendix H / Table 7.2 parameters.

    gyro      y = p,q,r + beta + eta                     (7.4)   sigma = 0.13 deg/s       (App H.1)
    accel     y = (F_aero+prop)/m  (specific force)      (7.2)   sigma = 0.0025 g         (App H.2)
    abs pres  y = rho g h_AGL + beta + eta               (7.8)   sigma = 0.01 kPa         (App H.3)
    diff pres y = rho Va^2 / 2 + beta + eta              (7.9)   sigma = 0.002 kPa        (App H.3)
    GPS n,e,h y = p + nu,  nu Gauss-Markov (7.14)        (7.15-17) Table 7.2, Ts_GPS = 1 s (App H.5)
    GPS Vg,chi from the wind triangle + noise            (7.22-23) sigma_V = 0.05 m/s, sigma_chi = sigma_V/Vg (7.21)

Biases: the book assumes pressure biases are zero or calibrated out (7.3.1/7.3.2) and that gyro
bias is calibrated (8.3.1), so the defaults are zero; App H's bias values are available via
`SensorParams(abs_pres_beta=125.0, diff_pres_beta=20.0)`.

GPS position error: Table 7.2 gives a nominal 1-sigma "bias" (slowly varying, 1/k_GPS = 16000 s) and
"random" component per axis. We model nu = GM process with that stationary std (initialised from its
stationary distribution) plus white noise with the random std; this reproduces the statistics quoted
for Fig. 7.10 (about 9.4 m total, 0.7 m noise for altitude). `gps_bias=False` turns the GM part off.

GPS samples are held (zero-order hold) between updates, like a receiver's last fix.
"""
from dataclasses import dataclass
import numpy as np

from params import P0
from tools import R_v_to_b_quat
from aero import forces_moments

DEG = np.pi / 180.0


@dataclass
class SensorParams:
    gyro_sigma: float = 0.13 * DEG
    gyro_beta: tuple = (0.0, 0.0, 0.0)
    accel_sigma: float = 0.0025 * 9.81
    abs_pres_sigma: float = 10.0          # Pa
    abs_pres_beta: float = 0.0
    diff_pres_sigma: float = 2.0          # Pa
    diff_pres_beta: float = 0.0
    Ts_gps: float = 1.0
    gps_bias_sigma: tuple = (4.7, 4.7, 9.2)
    gps_noise_sigma: tuple = (0.4, 0.4, 0.7)
    gps_tau: float = 16000.0
    gps_V_sigma: float = 0.05
    gps_bias: bool = True
    noise: bool = True


class Sensors:
    def __init__(self, P=P0, sp=None, seed=0):
        self.P, self.sp = P, sp or SensorParams()
        self.rng = np.random.default_rng(seed)
        s = self.sp
        self.nu = (self.rng.normal(0.0, s.gps_bias_sigma) if s.gps_bias else np.zeros(3))
        self.t_last_gps = -np.inf
        self.gps = None

    def _n(self, sigma, size=None):
        if not self.sp.noise:
            return np.zeros(size) if size else 0.0
        return self.rng.normal(0.0, sigma, size)

    def measure(self, t, x, delta, wind_ned=(0, 0, 0), gust_b=(0, 0, 0)):
        """x: 13-state quaternion plant state. Returns dict of measurements (SI units)."""
        P, s = self.P, self.sp
        uvw, e, pqr = x[3:6], x[6:10], x[10:13]
        R_vb = R_v_to_b_quat(e)
        fm, air = forces_moments(P, uvw, pqr, R_vb, delta, wind_ned, gust_b)
        f_grav = P.mass * P.gravity * R_vb[:, 2]
        accel = (fm[:3] - f_grav) / P.mass + self._n(s.accel_sigma, 3)          # (7.2): specific force
        gyro = pqr + np.asarray(s.gyro_beta) + self._n(s.gyro_sigma, 3)          # (7.4)
        h = -x[2]
        abs_pres = P.rho * P.gravity * h + s.abs_pres_beta + self._n(s.abs_pres_sigma)       # (7.8)
        diff_pres = 0.5 * P.rho * air["Va"] ** 2 + s.diff_pres_beta + self._n(s.diff_pres_sigma)  # (7.9)

        if self.gps is None or t - self.t_last_gps >= s.Ts_gps - 1e-9:
            self.t_last_gps = t
            if s.gps_bias:
                a = np.exp(-s.Ts_gps / s.gps_tau)
                self.nu = a * self.nu + np.sqrt(1 - a * a) * self.rng.normal(0.0, s.gps_bias_sigma)
            pos = np.array([x[0], x[1], h]) + self.nu + self._n(np.asarray(s.gps_noise_sigma), 3)
            v_ned = R_vb.T @ uvw                      # ground velocity = air velocity + wind (7.22-7.23)
            Vn, Ve = v_ned[0], v_ned[1]
            Vg = np.hypot(Vn, Ve)
            self.gps = dict(gps_n=pos[0], gps_e=pos[1], gps_h=pos[2],
                            gps_Vg=Vg + self._n(s.gps_V_sigma),
                            gps_course=np.arctan2(Ve, Vn) + self._n(s.gps_V_sigma / max(Vg, 1.0)))
        return dict(gyro_x=gyro[0], gyro_y=gyro[1], gyro_z=gyro[2],
                    accel_x=accel[0], accel_y=accel[1], accel_z=accel[2],
                    static_pres=abs_pres, diff_pres=diff_pres, **self.gps)
