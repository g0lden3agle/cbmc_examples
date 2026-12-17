"""MAV parameters (Aerosonde-class UAV used in the uavbook design project).

Values are from Appendix E (Tables E.1 and E.2). Where the table rounds
(e.g. b = 2.9 m, J_x = 0.824), the more precise BYU mavsim value is kept. Every
number is a plain field: edit it here and everything downstream follows.

Lateral coefficients use C_ell_* / C_n_* for what the text calls C_Mx_* / C_Mz_*
(roll and yaw moment coefficients, eqs 4.15-4.16 / 4.26).
"""
from dataclasses import dataclass
import numpy as np


@dataclass(frozen=True)
class MavParams:
    # ---- mass / inertia (kg, kg m^2) ----
    mass: float = 11.0
    Jx: float = 0.8244
    Jy: float = 1.135
    Jz: float = 1.759
    Jxz: float = 0.1204
    gravity: float = 9.81

    # ---- wing / air ----
    S_wing: float = 0.55
    b: float = 2.8956
    c: float = 0.18994
    rho: float = 1.2682
    e: float = 0.9          # Oswald efficiency
    # stall blending (eq 4.10)
    M: float = 50.0
    alpha0: float = 0.4712

    # ---- longitudinal coefficients ----
    C_L_0: float = 0.23
    C_L_alpha: float = 5.61
    C_L_q: float = 7.95
    C_L_delta_e: float = 0.13
    C_D_p: float = 0.043     # parasitic drag (eq 4.11)
    C_D_0: float = 0.0424    # linear drag model; unused (aero.C_D uses eq 4.11)
    C_D_alpha: float = 0.132
    C_D_q: float = 0.0
    C_D_delta_e: float = 0.0135
    C_m_0: float = 0.0135
    C_m_alpha: float = -2.74
    C_m_q: float = -38.21
    C_m_delta_e: float = -0.99

    # ---- lateral coefficients ----
    C_Y_0: float = 0.0
    C_Y_beta: float = -0.83
    C_Y_p: float = 0.0
    C_Y_r: float = 0.0
    C_Y_delta_a: float = 0.075
    C_Y_delta_r: float = 0.19
    C_ell_0: float = 0.0
    C_ell_beta: float = -0.13
    C_ell_p: float = -0.51
    C_ell_r: float = 0.25
    C_ell_delta_a: float = 0.17
    C_ell_delta_r: float = 0.0024
    C_n_0: float = 0.0
    C_n_beta: float = 0.073
    C_n_p: float = -0.069
    C_n_r: float = -0.095
    C_n_delta_a: float = -0.011
    C_n_delta_r: float = -0.069

    # ---- propulsion (eqs 4.17-4.22) ----
    D_prop: float = 0.508
    V_max: float = 44.4
    KV_rpm_per_volt: float = 145.0
    R_motor: float = 0.042
    i0: float = 1.5
    C_Q2: float = -0.01664
    C_Q1: float = 0.004970
    C_Q0: float = 0.005230
    C_T2: float = -0.1079
    C_T1: float = -0.06044
    C_T0: float = 0.09357

    # ---- derived quantities (recomputed automatically by dataclasses.replace) ----
    @property
    def AR(self): return self.b ** 2 / self.S_wing

    @property
    def KQ(self): return 60.0 / (2 * np.pi * self.KV_rpm_per_volt)   # footnote 2, ch. 4

    @property
    def KV(self): return self.KQ

    @property
    def Gamma(self): return self.Jx * self.Jz - self.Jxz ** 2

    @property
    def G1(self): return self.Jxz * (self.Jx - self.Jy + self.Jz) / self.Gamma
    @property
    def G2(self): return (self.Jz * (self.Jz - self.Jy) + self.Jxz ** 2) / self.Gamma
    @property
    def G3(self): return self.Jz / self.Gamma
    @property
    def G4(self): return self.Jxz / self.Gamma
    @property
    def G5(self): return (self.Jz - self.Jx) / self.Jy
    @property
    def G6(self): return self.Jxz / self.Jy
    @property
    def G7(self): return ((self.Jx - self.Jy) * self.Jx + self.Jxz ** 2) / self.Gamma
    @property
    def G8(self): return self.Jx / self.Gamma

    @property
    def J(self):
        return np.array([[self.Jx, 0.0, -self.Jxz],
                         [0.0, self.Jy, 0.0],
                         [-self.Jxz, 0.0, self.Jz]])


P0 = MavParams()

# Initial conditions: level flight at 100 m, 25 m/s north
INIT = dict(pn=0.0, pe=0.0, pd=-100.0, u=25.0, v=0.0, w=0.0,
            phi=0.0, theta=0.0, psi=0.0, p=0.0, q=0.0, r=0.0)
