"""Current sensors, DC-bus measurement and incremental encoder (float32 / Q31 at the interface)."""
import numpy as np

from params import SensorParams, f32


class Sensors:
    def __init__(self, motor, sp=None, seed=0):
        self.m, self.sp = motor, sp or SensorParams()
        self.rng = np.random.default_rng(seed)

    def encoder_q31(self):
        """Electrical angle as Q31 (INT32_MIN..INT32_MAX = [-pi, pi)), quantised to encoder counts."""
        P, sp = self.m.P, self.sp
        cnt = int(np.floor(self.m.x[3] / (2 * np.pi) * sp.enc_counts))
        off = int(round(sp.enc_offset / (2 * np.pi) * 2**32))
        q = (cnt * P.pp * (2**32 // sp.enc_counts) + off) % 2**32   # one turn = 2^32
        return q - 2**32 if q >= 2**31 else q

    def measure(self, vdc):
        sp = self.sp
        ia, ib, _ = self.m.phase_currents()
        n = self.rng.standard_normal(3) if (sp.i_noise or sp.vdc_noise) else np.zeros(3)
        clip = lambda v: float(np.clip(v, -sp.i_fs, sp.i_fs))
        return dict(ia=f32(clip(ia + sp.i_noise * n[0])), ib=f32(clip(ib + sp.i_noise * n[1])),
                    vdc=f32(vdc + sp.vdc_noise * n[2]), theta_enc=self.encoder_q31())
