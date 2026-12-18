"""Plant, inverter, sensor and harness parameters for the FOC case study (SI units)."""
from dataclasses import dataclass
import numpy as np

TS = 50e-6                 # controller / PWM sample time [s] (20 kHz)


@dataclass
class MotorParams:
    pp: int = 4            # pole pairs
    Rs: float = 0.3        # stator resistance [ohm]
    Ld: float = 0.5e-3     # d-axis inductance [H]
    Lq: float = 0.5e-3     # q-axis inductance [H]
    psi: float = 7e-3      # PM flux linkage [Wb]
    J: float = 2e-5        # rotor inertia [kg m^2]
    B: float = 2e-5        # viscous friction [N m s/rad]
    Tc: float = 0.002      # Coulomb friction [N m] (smoothed by tanh)
    vdc: float = 24.0      # nominal DC bus [V]
    substeps: int = 10     # RK4 sub-steps per controller sample (5 us)


@dataclass
class SensorParams:
    i_fs: float = 40.0         # current sensor clips at +-i_fs [A]
    i_noise: float = 0.0       # rms current noise [A] (set by --noise)
    enc_counts: int = 4096     # encoder counts per mechanical revolution
    enc_offset: float = 0.0    # encoder mounting error [electrical rad] (0 = aligned)
    vdc_noise: float = 0.0     # rms bus voltage measurement noise [V]


# Quantities the controller designer needs (also in README):
I_TRIP = 12.0              # |(id,iq)| trip level assumed by the scenarios [A]
I_Q_MAX = 8.0              # q-current limit assumed by the scenarios [A]
W_MAX = 450.0              # mechanical speed above which scenarios do not go [rad/s]


def f32(x):
    return float(np.float32(x))
