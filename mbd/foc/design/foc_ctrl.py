"""PMSM field-oriented controller as an X2C FiP32 (Q31) block graph, Ts = 50 us.

Signal flow (all Q31 per unit between the input and output conversion blocks):

    ia, ib, vdc, w_ref (float32) --Real2Int--Saturation-->  [inp]
    [clarke]  i_alpha = ia, i_beta = (ia + 2 ib)/sqrt(3)
    [angle]   theta = closed_loop ? theta_enc : open-loop angle (uI of the rate-limited w_ref, wraps)
    [park]    Sin/Cos once, id/iq = Park(i_alpha, i_beta)
    [speed]   w_est = PT1(gain * (theta_enc - z^-1 theta_enc)) (uSub wraps at +-pi);
              RateLimiter(w_ref) -> PILimit -> iq_ref
    [curr]    d/q PILimit (limit +-vmax) + decoupling feed-forward
    [vlim]    L2Norm circle limitation (Div, Mult), DC-bus compensation (Div)
    [mod]     inverse Park/Clarke, min-max zero-sequence injection, duty = 1/2 + k v, Saturation
    [prot]    over-current latch (LoopBreaker_Bool) until enable falls; fault or !enable -> duties 1/2, PIs reset

Per unit: I_B, V_B (= Vdc_B), W_B (mechanical), angle 1.0 = pi. The I/O lists are the C interface
(doc/foc/controller_interface.md); model/foc/foc_ctrl_io.h is generated from them by gen_io.py.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import numpy as np                                    # noqa: E402

from x2cgraph import Graph, convert, q_format         # noqa: E402

TS = 50e-6
FOC_CTRL_TS = TS

# motor (the harness model/foc/params.py uses the same)
PP, RS, LD, LQ, PSI = 4, 0.3, 0.5e-3, 0.5e-3, 7e-3
J_NOM = 2e-5                  # inertia assumed for the speed-loop design
KT = 1.5 * PP * PSI

# per-unit bases
I_B = 20.0                    # A      (sensor clips at +-40 A; the controller clips at +-0.95 pu)
V_B = 32.0                    # V      phase voltage base, also the DC-bus base (vdc_pu = vdc / 32)
W_B = 600.0                   # rad/s  mechanical speed base

# limits
I_TRIP = 12.0                 # A      over-current latch level on |(id, iq)|
I_Q_MAX = 8.0                 # A      speed PI output limit
VMAX_UTIL = 0.95              # voltage-circle radius as a fraction of vdc/sqrt(3)
W_REF_MAX = 0.9               # pu     |w_ref| clamp (540 rad/s)
VDC_MIN = 0.1                 # pu     vdc clamp (3.2 V), keeps the Divs sane
DUTY_MAX = 1.0 - 2.0 ** -20   # strictly below 1.0f after Int2Real
T_RAMP = 0.2                  # s      full-scale (W_B) ramp time of the speed reference: 3000 rad/s^2
FC_W = 80.0                   # Hz     speed estimate PT1
S3 = math.sqrt(3.0)

# ------------------------------------------------------------------------------------------------ I/O
# (name, c type, unit, description); order is the C struct field order (fixed ABI)
INPUTS = [
    ("ia", "float", "A", "phase a current"),
    ("ib", "float", "A", "phase b current"),
    ("vdc", "float", "V", "DC-bus voltage"),
    ("w_ref", "float", "rad/s", "speed command, mechanical"),
    ("theta_enc", "int32_t", "Q31", "electrical angle, INT32_MIN..INT32_MAX = [-pi, pi)"),
    ("enable", "uint8_t", "0/1", "controller enable"),
    ("closed_loop", "uint8_t", "0/1", "1 = encoder angle, 0 = open-loop start-up angle"),
]
OUTPUTS = [
    ("duty_a", "float", "-", "phase a duty [0,1)"),
    ("duty_b", "float", "-", "phase b duty"),
    ("duty_c", "float", "-", "phase c duty"),
    ("id", "float", "A", "measured d current"),
    ("iq", "float", "A", "measured q current"),
    ("w_est", "float", "rad/s", "estimated mechanical speed"),
    ("fault", "uint8_t", "0/1", "latched over-current"),
]
_IN_TYPE = {"ia": "f32", "ib": "f32", "vdc": "f32", "w_ref": "f32", "theta_enc": "q31", "enable": "bool",
            "closed_loop": "bool"}


# ------------------------------------------------------------------------------------------ design
def design():
    """Real-valued design parameters (also printed by `python3 foc_ctrl.py`)."""
    kw = KT * I_B / (J_NOM * W_B)          # w_pu' = kw * iq_pu
    wn, zeta = 2 * math.pi * 25.0, 0.9     # speed loop pole placement
    kp_i = LQ / (2 * 1.5 * TS) * I_B / V_B  # technical optimum, Ta = 1.5 Ts, in per unit
    ti = LQ / RS
    return dict(
        kp_w=2 * zeta * wn / kw, ki_w=wn ** 2 / kw, kw=kw,
        kp_i=kp_i, ki_i=kp_i / ti,
        k_l=PP * W_B * LQ * I_B / V_B, k_psi=PP * W_B * PSI / V_B,
        k_speed=math.pi / (TS * PP * W_B),
        ki_theta=PP * W_B / math.pi,
        k_mod=VMAX_UTIL / S3,
        vmax_k=VMAX_UTIL / S3,
    )


def build():
    d = design()
    g = Graph("foc_ctrl", TS)
    u = {n: g.inport(n, _IN_TYPE[n]) for n, *_ in INPUTS}

    def r2i(x, scale, name):
        return g.add("Real2Int", [x], {"Scale": scale}, name=name)

    zero = None
    with g.scope("inp"):
        zero = g.const(0.0, name="zero")
        ia = g.sat(r2i(u["ia"], I_B, "ia_q"), -0.95, 0.95, name="ia_s")
        ib = g.sat(r2i(u["ib"], I_B, "ib_q"), -0.95, 0.95, name="ib_s")
        vdc = g.sat(r2i(u["vdc"], V_B, "vdc_q"), VDC_MIN, 0.999, name="vdc_s")
        w_ref = g.sat(r2i(u["w_ref"], W_B, "w_ref_q"), -W_REF_MAX, W_REF_MAX, name="w_ref_s")
        cl_q = g.op("Bool2Q31", u["closed_loop"], name="closed_loop_q")
    enable = u["enable"]

    # latch register, created first so the angle/ramp can use last sample's state
    with g.scope("prot"):
        fault_prev, set_fault = g.loop_cell("bool", "fault_prev")
        active_prev = g.op("And", enable, g.op("Not", fault_prev, name="nfault_prev"), name="active_prev")

    with g.scope("clarke"):
        i_alpha = ia
        i_beta = g.op("Add", g.gain(ia, 1 / S3, name="ia_k"), g.gain(ib, 2 / S3, name="ib_k"), name="i_beta")

    with g.scope("speed"):
        theta_z = g.delay(u["theta_enc"], name="theta_z")
        dtheta = g.op("uSub", u["theta_enc"], theta_z, name="dtheta")
        started = g.delay(g.bconst(True, "one"), name="started")
        dtheta_ok = g.switch(g.op("Bool2Q31", started, name="started_q"), dtheta, zero, 0.5, name="dtheta_ok")
        w_est = g.pt1(g.gain(dtheta_ok, d["k_speed"], name="w_raw"), FC_W, name="w_est")

    with g.scope("angle"):
        # flying restart: the ramp starts from the estimated speed (w_est tracks the encoder while disabled)
        w_rl = g.rate_limiter(w_ref, w_est, active_prev, T_RAMP, T_RAMP, name="w_ref_rl")
        theta_ol = g.ui(w_rl, u["theta_enc"], active_prev, d["ki_theta"], name="theta_ol")
        theta = g.switch(cl_q, u["theta_enc"], theta_ol, thresh=0.5, name="theta")

    with g.scope("park"):
        sin, cos = g.op("Sin", theta, name="sin"), g.op("Cos", theta, name="cos")
        id_ = g.op("Add", g.op("Mult", i_alpha, cos, name="a_c"), g.op("Mult", i_beta, sin, name="b_s"),
                   name="id")
        iq = g.op("Sub", g.op("Mult", i_beta, cos, name="b_c"), g.op("Mult", i_alpha, sin, name="a_s"),
                  name="iq")

    with g.scope("prot"):
        i_mag = g.op("L2Norm", id_, iq, name="i_mag")
        over = g.op("Q312Bool", g.switch(i_mag, g.const(1.0, name="one"), zero, I_TRIP / I_B, name="over_q"),
                    name="over")
        fault = g.op("And", enable, g.op("Or", over, fault_prev, name="over_or_latched"), name="fault")
        set_fault(fault)
        active = g.op("And", enable, g.op("Not", fault, name="nfault"), name="active")
        active_q = g.op("Bool2Q31", active, name="active_q")

    with g.scope("curr"):
        vmax = g.gain(vdc, d["vmax_k"], name="vmax")
        vmin = g.op("Negation", vmax, name="vmin")
        with g.scope("w"):
            iq_ref = g.pi_limit(g.op("Sub", w_rl, w_est, name="err"),
                                d["kp_w"], d["ki_w"], g.const(-I_Q_MAX / I_B, name="lo"),
                                g.const(I_Q_MAX / I_B, name="hi"), active, zero, name="pi")
        ed = g.op("Sub", zero, id_, name="err_d")
        eq = g.op("Sub", iq_ref, iq, name="err_q")
        pi_d = g.pi_limit(ed, d["kp_i"], d["ki_i"], vmin, vmax, active, zero, name="pi_d")
        pi_q = g.pi_limit(eq, d["kp_i"], d["ki_i"], vmin, vmax, active, zero, name="pi_q")
        ff_d = g.gain(g.op("Mult", w_est, iq, name="w_iq"), -d["k_l"], name="ff_d")
        ff_q = g.op("Add", g.gain(g.op("Mult", w_est, id_, name="w_id"), d["k_l"], name="ff_q_l"),
                    g.gain(w_est, d["k_psi"], name="ff_q_psi"), name="ff_q")
        vd = g.op("Add", pi_d, ff_d, name="vd")
        vq = g.op("Add", pi_q, ff_q, name="vq")

    with g.scope("vlim"):
        v_mag = g.op("L2Norm", vd, vq, name="v_mag")
        scale = g.op("Div", vmax, v_mag, name="scale")           # >= 1.0 saturates to INT32_MAX: no limiting
        vd_l = g.op("Mult", vd, scale, name="vd_l")
        vq_l = g.op("Mult", vq, scale, name="vq_l")
        md = g.op("Div", vd_l, vmax, name="md")                  # modulation index, unit = vmax
        mq = g.op("Div", vq_l, vmax, name="mq")

    with g.scope("mod"):
        m_a = g.op("Sub", g.op("Mult", md, cos, name="d_c"), g.op("Mult", mq, sin, name="q_s"), name="m_alpha")
        m_b = g.op("Add", g.op("Mult", md, sin, name="d_s"), g.op("Mult", mq, cos, name="q_c"), name="m_beta")
        h_a = g.gain(m_a, -0.5, name="a_half")
        h_b = g.gain(m_b, S3 / 2, name="b_s3")
        va, vb, vc = m_a, g.op("Add", h_a, h_b, name="vb"), g.op("Sub", h_a, h_b, name="vc")
        mx = g.op("Maximum", g.op("Maximum", va, vb, name="max_ab"), vc, name="vmax_ph")
        mn = g.op("Minimum", g.op("Minimum", va, vb, name="min_ab"), vc, name="vmin_ph")
        off = g.gain(g.op("Add", mx, mn, name="mid"), -0.5, name="offset")
        half = g.const(0.5, name="half")
        duties = []
        for ph, v in zip("abc", (va, vb, vc)):
            x = g.gain(g.op("Add", v, off, name=f"v{ph}_zs"), d["k_mod"], name=f"v{ph}_k")
            dty = g.sat(g.op("Add", x, half, name=f"d{ph}_raw"), 0.0, DUTY_MAX, name=f"d{ph}_sat")
            duties.append(g.switch(active_q, dty, half, 0.5, name=f"d{ph}"))

    outs = {}
    for ph, dty in zip("abc", duties):
        outs["duty_" + ph] = g.add("Int2Real", [dty], {"Scale": 1.0}, name=f"duty_{ph}_f")
    outs["id"] = g.add("Int2Real", [id_], {"Scale": I_B}, name="id_f")
    outs["iq"] = g.add("Int2Real", [iq], {"Scale": I_B}, name="iq_f")
    outs["w_est"] = g.add("Int2Real", [w_est], {"Scale": W_B}, name="w_est_f")
    outs["fault"] = fault
    for n, *_ in OUTPUTS:
        g.outport("o_" + n, outs[n])
    return g, d


# ------------------------------------------------------------------------------- python controller
class PyController:
    """The generated code's behaviour in Python: init() / step(dict) -> dict (names of foc_ctrl_io.h)."""

    def __init__(self, generated=True):
        self.g, _ = build()
        self.r = self.g.compile()
        gen = os.path.join(HERE, "..", "generated", "X2C.c")
        if generated and os.path.exists(gen):
            import x2c_order
            self.r.use_params(x2c_order.params_from_x2c(gen))
            self.r.use_order(x2c_order.order_from_x2c(gen, self.g))
        self.init()

    def init(self):
        self.r.reset()

    def step(self, inp):
        o = self.r.step({"ia": inp["ia"], "ib": inp["ib"], "vdc": inp["vdc"], "w_ref": inp["w_ref"],
                         "theta_enc": int(inp["theta_enc"]), "enable": bool(inp["enable"]),
                         "closed_loop": bool(inp["closed_loop"])})
        res = {n: float(np.float32(o["o_" + n])) for n, c, *_ in OUTPUTS if c == "float"}
        res["fault"] = 1 if o["o_fault"] else 0
        return res


def make_py_controller():
    return PyController()


if __name__ == "__main__":
    g, d = build()
    kinds = {}
    for b in g.blocks:
        kinds[b.kind] = kinds.get(b.kind, 0) + 1
    print(f"{len(g.blocks)} blocks:", dict(sorted(kinds.items())))
    print(f"bases: I_B={I_B} A  V_B=Vdc_B={V_B} V  W_B={W_B} rad/s (mech)  angle 1.0 = pi  Ts={TS}")
    print("design (real):")
    for k, v in d.items():
        print(f"  {k:10s} = {v: .6g}")
    print("integer parameters (X2C conversion, ConvFnc_*_FiP32):")
    for b in g.blocks:
        if b.kind in ("PILimit", "PT1", "uI", "RateLimiter", "Gain", "Real2Int", "Int2Real"):
            real = {k: v for k, v in b.params.items() if k not in ("ts_fact", "method")}
            print(f"  {b.name:22s} {b.kind:11s} real={real}  int={convert(b.kind, b.params, TS)}")
