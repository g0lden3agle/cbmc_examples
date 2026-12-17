"""Section 4.4: steady wind + Dryden gusts (Table 4.1, Dryden transfer functions).

Each Dryden filter is discretized exactly (zero-order hold) at the sample time Ts
and driven by white noise scaled so the output standard deviation equals sigma,
independent of Ts. (Dryden's PSD convention needs input PSD = pi, i.e. discrete
variance pi/Ts; test_ch4.py verifies the resulting statistics numerically.)
"""
import numpy as np
from scipy import signal

# name: (Lu = Lv, Lw, sigma_u = sigma_v, sigma_w)   [altitude column of Table 4.1 omitted]
DRYDEN_TABLE = {
    "low_light": (200.0, 50.0, 1.06, 0.7),
    "low_moderate": (200.0, 50.0, 2.12, 1.4),
    "medium_light": (533.0, 533.0, 1.5, 1.5),
    "medium_moderate": (533.0, 533.0, 3.0, 3.0),
}


class DrydenGust:
    def __init__(self, Ts, Va0=25.0, intensity="low_light", seed=None):
        Luv, Lw, s_uv, s_w = DRYDEN_TABLE[intensity]
        self.Ts = Ts
        self.rng = np.random.default_rng(seed)
        Hu = ([s_uv * np.sqrt(2 * Va0 / (np.pi * Luv))], [1, Va0 / Luv])
        Hv = ([s_uv * np.sqrt(3 * Va0 / (np.pi * Luv)),
               s_uv * np.sqrt(3 * Va0 / (np.pi * Luv)) * Va0 / (np.sqrt(3) * Luv)],
              [1, 2 * Va0 / Luv, (Va0 / Luv) ** 2])
        Hw = ([s_w * np.sqrt(3 * Va0 / (np.pi * Lw)),
               s_w * np.sqrt(3 * Va0 / (np.pi * Lw)) * Va0 / (np.sqrt(3) * Lw)],
              [1, 2 * Va0 / Lw, (Va0 / Lw) ** 2])
        self.filters = []
        for num, den in (Hu, Hv, Hw):
            A, B, C, D, _ = signal.cont2discrete(signal.tf2ss(num, den), Ts, method="zoh")
            self.filters.append([A, B, C, D, np.zeros((A.shape[0], 1))])
        self.noise_std = np.sqrt(np.pi / Ts)

    def update(self):
        """Advance one Ts; returns gust (u_wg, v_wg, w_wg) in the body frame [m/s]."""
        out = np.empty(3)
        for i, f in enumerate(self.filters):
            A, B, C, D, xs = f
            n = self.rng.normal(0.0, self.noise_std)
            out[i] = (C @ xs + D * n).item()
            f[4] = A @ xs + B * n
        return out
