"""A tiny X2C block-diagram DSL for FiP32 (Q31) controllers.

One Python description of a controller drives two things:

  * a *bit-exact integer interpreter* whose block updates copy the X2C Free FiP32 library sources
    (`$X2C_ROOT/Library/*/Controller/src/<Block>_FiP32.c`, BSD) line for line: Python ints with explicit
    int32/int64 wrap, arithmetic shifts, C truncating division, float32 rounding via numpy;
  * a Scilab script (see `xcos_emit.py`) that builds the same diagram from X2C Xcos blocks, so X2C can
    generate the C code.

Signals have a type: "q31" (int32, 1.0 = 2^31), "bool", or "f32" (float32, only at the I/O boundary).
`Graph` checks the types on every connection.

Integer block parameters (gain mantissa + shift, PI coefficients, ...) are what X2C's conversion
functions (`Library/*/Conversion/C/src/ConvFnc_*_FiP32.c`) compute from the real-valued mask parameters.
`convert()` ports them for design time; once code is generated, `Runner.use_params()` adopts the values
actually written into X2C.c (see x2c_order.py) and `Runner.use_order()` the exact block order.

Execution order follows what the X2C transformation does: every LoopBreaker runs first, then the rest in
dependency order.
"""
from contextlib import contextmanager
import math
import os
import re

import numpy as np

F32 = np.float32
INT32_MAX = 0x7FFFFFFF
INT32_MIN = -0x80000000
INT64_MIN = -(1 << 63)
X2C_ROOT = os.environ.get("X2C_ROOT", os.path.expanduser("~/Documents/X2C"))


# ------------------------------------------------------------------------------------- C integer helpers
def i32(x):
    x &= 0xFFFFFFFF
    return x - (1 << 32) if x >> 31 else x


def i64(x):
    x &= 0xFFFFFFFFFFFFFFFF
    return x - (1 << 64) if x >> 63 else x


def cdiv(a, b):
    """C99 integer division: truncates toward zero."""
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


def sat32(x):
    """`if (r > INT32_MAX) r = INT32_MAX; else if (r < -INT32_MAX) r = -INT32_MAX;` (note: not INT32_MIN)."""
    return INT32_MAX if x > INT32_MAX else (-INT32_MAX if x < -INT32_MAX else x)


def abs32(x):
    """CommonFcts getAbsValI32."""
    return INT32_MAX if x == INT32_MIN else abs(x)


def f2i64(x):
    """(int64)float on x86-64 (cvttss2si): truncation toward zero; NaN and out-of-range give INT64_MIN.
    Out-of-range is undefined behaviour in C99 6.3.1.4; the interface contract excludes it."""
    if x != x or abs(x) >= 9.223372036854775808e18:
        return INT64_MIN
    return int(x)


def _read_table(fname, tname):
    src = open(os.path.join(X2C_ROOT, "Controller", "Common", fname)).read()
    m = re.search(tname + r"\[257\]\s*=\s*\{(.*?)\}", src, re.S)
    t = [int(v) for v in re.findall(r"-?\d+", m.group(1))]
    assert len(t) == 257, (tname, len(t))
    return t


SIN_TABLE = _read_table("Sin_Data.c", "Sin_Table32")
SQRT_TABLE = _read_table("Sqrt_Data.c", "Sqrt_Table32")
HALFPI = 0x40000000


def lookup(table, index):
    """CommonFcts lookupTableInt32: top 8 bits select the segment, linear interpolation with the low 24."""
    idx = index & 0xFFFFFFFF
    k = idx >> 24
    value = table[k]
    d = i32(table[k + 1] - value)
    return i32(value + i32((d * (idx & 0xFFFFFF)) >> 24))


# ----------------------------------------------------------------------------- X2C parameter conversion
def q_format(dec, max_bits=32):
    """CommonFcts getQFormat (float64 arithmetic)."""
    lim = abs(min(max(float(dec), -float(INT32_MAX)), float(INT32_MAX)))
    max_value = (1 << (max_bits - 1)) - 1
    q = max_bits
    while True:
        q -= 1
        real = lim * float(1 << q)
        if not (q > 0 and real >= max_value):
            return q


def qx32(dec, q):
    """CommonFcts getQx32Value."""
    return sat32(f2i64(float(dec) * float(1 << q)))


def convert(kind, p, Ts):
    """Real mask parameters -> the integer fields X2C writes into X2C.c (ConvFnc_<kind>_FiP32.c)."""
    ts = Ts * p.get("ts_fact", 1.0)
    if kind == "Gain":
        sfr = q_format(p["Gain"])
        return {"V": qx32(p["Gain"], sfr), "sfr": sfr}
    if kind == "Constant":
        return {"K": qx32(p["Value"], 31)}
    if kind == "Saturation":
        return {"max": qx32(p["max"], 31), "min": qx32(p["min"], 31)}
    if kind == "AutoSwitch":
        assert p["Thresh_up"] >= p["Thresh_down"]
        return {"Thresh_up": qx32(p["Thresh_up"], 31), "Thresh_down": qx32(p["Thresh_down"], 31)}
    if kind == "PILimit":
        b0, b1 = p["Ki"] * ts, p["Kp"]
        s0, s1 = q_format(b0), q_format(b1)
        return {"b0": qx32(b0, s0), "b1": qx32(b1, s1), "sfrb0": s0, "sfrb1": s1,
                "initHandling": 0 if p["initHandling"] == "initialize integral" else 1}
    if kind == "PT1":
        wc = 2.0 * math.pi * abs(p["fc"])
        if p["method"] == "zoh":
            a0 = -math.exp(-wc * ts)
            b0 = (1 + a0) * p["V"]
            b1 = 0.0
        else:
            x = wc * ts
            a0 = (x - 2) / (x + 2)
            b0 = b1 = p["V"] * x / (x + 2)
        sa, sb = q_format(a0), q_format(b0)
        return {"b0": qx32(b0, sb), "b1": qx32(b1, sb), "a0": qx32(a0, sa), "sfrb": sb, "sfra": sa}
    if kind == "uI":
        b0 = p["Ki"] * ts
        s = q_format(b0)
        return {"b0": qx32(b0, s), "sfr": s}
    if kind == "RateLimiter":
        tr, tf = max(p["Tr"], ts), max(p["Tf"], ts)
        return {"RateUp": qx32(ts / tr, 31), "RateDown": qx32(ts / tf, 31)}
    if kind == "Real2Int":
        return {"scale": float(F32(2147483648.0 / p["Scale"]))}
    if kind == "Int2Real":
        return {"scale": float(F32(p["Scale"] * (1.0 / 2147483648.0)))}
    return {}


# ---------------------------------------------------------------------------------------------- blocks
# kind -> Xcos interface function, implementation string (graphics.exprs(7)), input types, output type,
# mask parameters in exprs order. A block takes a clock (event) input in Xcos iff it has "ts_fact".
SPECS = {
    "Add":         ("x2c_Add",       "FiP32",          ["q31", "q31"], "q31", []),
    "Sub":         ("x2c_Sub",       "FiP32",          ["q31", "q31"], "q31", []),
    "Mult":        ("x2c_Mult",      "FiP32",          ["q31", "q31"], "q31", []),
    "Div":         ("x2c_Div",       "FiP32",          ["q31", "q31"], "q31", []),
    "Negation":    ("x2c_Negation",  "FiP32",          ["q31"], "q31", []),
    "Abs":         ("x2c_Abs",       "FiP32",          ["q31"], "q31", []),
    "Sin":         ("x2c_Sin",       "FiP32",          ["q31"], "q31", []),
    "Cos":         ("x2c_Cos",       "FiP32",          ["q31"], "q31", []),
    "L2Norm":      ("x2c_L2Norm",    "FiP32",          ["q31", "q31"], "q31", []),
    "uAdd":        ("x2c_uAdd",      "FiP32",          ["q31", "q31"], "q31", []),
    "uSub":        ("x2c_uSub",      "FiP32",          ["q31", "q31"], "q31", []),
    "Gain":        ("x2c_Gain",      "FiP32",          ["q31"], "q31", ["Gain"]),
    "Constant":    ("x2c_Constant",  "FiP32",          [], "q31", ["Value"]),
    "Saturation":  ("x2c_Saturation", "FiP32",         ["q31"], "q31", ["max", "min"]),
    "Maximum":     ("x2c_Maximum",   "FiP32",          ["q31", "q31"], "q31", []),
    "Minimum":     ("x2c_Minimum",   "FiP32",          ["q31", "q31"], "q31", []),
    "AutoSwitch":  ("x2c_AutoSwitch", "FiP32",         ["q31", "q31", "q31"], "q31", ["Thresh_up", "Thresh_down"]),
    "LoopBreaker": ("x2c_LoopBreaker", "FiP32",        ["q31"], "q31", []),
    "RateLimiter": ("x2c_RateLimiter", "FiP32",        ["q31", "q31", "bool"], "q31", ["Tr", "Tf", "ts_fact"]),
    "Real2Int":    ("x2c_Real2I",    "Float32_FiP32",  ["f32"], "q31", ["Scale"]),
    "Int2Real":    ("x2c_Int2Re",    "FiP32_Float32",  ["q31"], "f32", ["Scale"]),
    "Constant_Bool":    ("x2c_Constant",    "Bool",    [], "bool", ["Value"]),
    "LoopBreaker_Bool": ("x2c_LoopBreaker", "Bool",    ["bool"], "bool", []),
    "Not":         ("x2c_Not",       "Bool",           ["bool"], "bool", []),
    "And":         ("x2c_And",       "Bool",           ["bool", "bool"], "bool", []),
    "Or":          ("x2c_Or",        "Bool",           ["bool", "bool"], "bool", []),
    "Bool2Q31":    ("x2c_TypeConv",  "Bool_FiP32",     ["bool"], "q31", []),
    "Q312Bool":    ("x2c_TypeConv",  "FiP32_Bool",     ["q31"], "bool", []),
    "Delay":       ("x2c_Delay",     "FiP32",          ["q31"], "q31", ["ts_fact"]),
    "Delay_Bool":  ("x2c_Delay",     "Bool",           ["bool"], "bool", ["ts_fact"]),
    "PT1":         ("x2c_PT1",       "FiP32",          ["q31"], "q31", ["V", "fc", "ts_fact", "method"]),
    "PILimit":     ("x2c_PILimit",   "FiP32",          ["q31", "q31", "q31", "q31", "bool"], "q31",
                    ["Kp", "Ki", "initHandling", "ts_fact"]),
    "uI":          ("x2c_uI",        "FiP32",          ["q31", "q31", "bool"], "q31", ["Ki", "ts_fact"]),
    "Inport_q31":  ("x2c_Inport",    "int32",          [], "q31", ["ts_fact"]),
    "Inport_bool": ("x2c_Inport",    "bool",           [], "bool", ["ts_fact"]),
    "Inport_f32":  ("x2c_Inport",    "float32",        [], "f32", ["ts_fact"]),
    "Outport_q31": ("x2c_Outport",   "int32",          ["q31"], "q31", ["ts_fact"]),
    "Outport_bool": ("x2c_Outport",  "bool",           ["bool"], "bool", ["ts_fact"]),
    "Outport_f32": ("x2c_Outport",   "float32",        ["f32"], "f32", ["ts_fact"]),
}
INIT_HANDLING = {0: "initialize integral", 1: "initialize output"}
LOOP_BREAKERS = ("LoopBreaker", "LoopBreaker_Bool")
SOURCE_KINDS = ("Constant", "Constant_Bool", "Inport_q31", "Inport_bool", "Inport_f32")
PARAM_FIELDS = {"Gain": ("V", "sfr"), "Constant": ("K",), "Saturation": ("max", "min"),
                "AutoSwitch": ("Thresh_up", "Thresh_down"),
                "PILimit": ("b0", "b1", "sfrb0", "sfrb1", "initHandling"),
                "PT1": ("b0", "b1", "a0", "sfrb", "sfra"), "uI": ("b0", "sfr"),
                "RateLimiter": ("RateUp", "RateDown"), "Real2Int": ("scale",), "Int2Real": ("scale",)}


def needs_clock(kind):
    return "ts_fact" in SPECS[kind][4]


class Block:
    def __init__(self, graph, kind, name, inputs, params):
        self.g, self.kind, self.name, self.inputs, self.params = graph, kind, name, inputs, params
        self.fn, self.impl, self.in_types, self.out_type, self.mask = SPECS[kind]
        self.scope = name.rsplit("/", 1)[0] if "/" in name else ""
        self.label = name.rsplit("/", 1)[-1]
        self.out = Sig(self)
        self.c_params = None
        self.reset()

    @property
    def conv_kind(self):
        return "Constant" if self.kind == "Constant_Bool" else self.kind

    def reset(self):
        """<Block>_FiP32_Init() plus the parameter values."""
        self.Out = False if self.out_type == "bool" else (0.0 if self.out_type == "f32" else 0)
        self.in_old = False if self.kind == "Delay_Bool" else 0
        self.i_old = 0
        self.enable_old = False
        self.status = None
        p = dict(convert(self.conv_kind, self.params, self.g.Ts))
        if self.c_params:                              # integers as X2C wrote them
            p.update(self.c_params)
        self.p = p
        if self.kind == "Constant":
            self.Out = p["K"]
        elif self.kind == "Constant_Bool":
            self.Out = bool(self.params["Value"])

    def update(self):
        getattr(self, "u_" + self.kind)(*[s.block for s in self.inputs])

    def u_Add(self, a, b): self.Out = sat32(a.Out + b.Out)
    def u_Sub(self, a, b): self.Out = sat32(a.Out - b.Out)

    def u_Mult(self, a, b):
        # the C code rewrites its *input* in place (IN1 is `*block->In1`), i.e. the source block's output
        if a.Out == INT32_MIN:
            a.Out = INT32_MIN + 1
        if b.Out == INT32_MIN:
            b.Out = INT32_MIN + 1
        self.Out = i32((a.Out * b.Out) >> 31)

    def u_Div(self, n, d):
        num, den = n.Out, d.Out
        if abs32(num) >= abs32(den):
            if num == 0 and den == 0:
                self.Out = 0
            elif (num > 0 and den >= 0) or (num < 0 and den < 0):
                self.Out = INT32_MAX
            else:
                self.Out = -INT32_MAX
        else:
            self.Out = i32(cdiv(num << 31, den))

    def u_Negation(self, a): self.Out = INT32_MAX if a.Out == INT32_MIN else -a.Out
    def u_Abs(self, a): self.Out = abs32(a.Out)
    def u_Sin(self, a): self.Out = lookup(SIN_TABLE, a.Out)
    def u_Cos(self, a): self.Out = lookup(SIN_TABLE, i32(HALFPI - a.Out))

    def u_L2Norm(self, a, b):
        t = i64(i64(a.Out * a.Out + b.Out * b.Out) >> 31)   # the sum can reach 2^63 (wraps in C)
        self.Out = lookup(SQRT_TABLE, sat32(t))

    def u_uAdd(self, a, b): self.Out = i32(a.Out + b.Out)
    def u_uSub(self, a, b): self.Out = i32(a.Out - b.Out)

    def u_Gain(self, a):
        self.Out = sat32((a.Out * self.p["V"]) >> self.p["sfr"])

    def u_Constant(self): pass
    def u_Constant_Bool(self): pass

    def u_Saturation(self, a):
        y = a.Out
        self.Out = self.p["max"] if y > self.p["max"] else (self.p["min"] if y < self.p["min"] else y)

    def u_Maximum(self, a, b): self.Out = a.Out if a.Out >= b.Out else b.Out
    def u_Minimum(self, a, b): self.Out = a.Out if a.Out <= b.Out else b.Out

    def u_AutoSwitch(self, a, sw, c):
        if sw.Out >= self.p["Thresh_up"]:
            self.status = a
        elif sw.Out < self.p["Thresh_down"]:
            self.status = c
        assert self.status is not None, "AutoSwitch between thresholds before first selection"
        self.Out = self.status.Out

    def u_LoopBreaker(self, a): self.Out = a.Out
    u_LoopBreaker_Bool = u_LoopBreaker

    def u_Not(self, a): self.Out = not a.Out
    def u_And(self, a, b): self.Out = a.Out and b.Out
    def u_Or(self, a, b): self.Out = a.Out or b.Out
    def u_Bool2Q31(self, a): self.Out = INT32_MAX if a.Out else 0
    def u_Q312Bool(self, a): self.Out = a.Out != 0

    def u_Delay(self, a):
        self.Out = self.in_old
        self.in_old = a.Out
    u_Delay_Bool = u_Delay

    def u_PT1(self, a):
        p = self.p
        t = (p["b0"] * self.in_old + p["b1"] * a.Out) >> p["sfrb"]
        t -= (p["a0"] * self.Out) >> p["sfra"]
        self.in_old = a.Out
        self.Out = sat32(t)

    def u_uI(self, a, init, en):
        p = self.p
        if en.Out:
            if not self.enable_old:
                self.i_old = init.Out << 31
            self.Out = i32(self.i_old >> 31)
            self.i_old = i64(self.i_old + i64((p["b0"] * a.Out) << (31 - p["sfr"])))
        else:
            self.Out = 0
        self.enable_old = bool(en.Out)

    def u_PILimit(self, a, init, up, down, en):
        p = self.p
        IN, UP, DOWN = a.Out, up.Out, down.Out
        if en.Out:
            yp = (p["b1"] * IN) >> p["sfrb1"]
            if not self.enable_old:
                if p["initHandling"] == 0:
                    self.i_old = init.Out << 31
                    y = yp + init.Out
                elif p["initHandling"] == 1:
                    y = UP if init.Out > UP else (DOWN if init.Out < DOWN else init.Out)
                    self.i_old = i64((y - yp) << 31) if p["b0"] != 0 else 0
                else:
                    y = 0
            else:
                y = yp + (self.i_old >> 31)
            if y > UP:
                y, clamp = UP, IN > 0
            elif y < DOWN:
                y, clamp = DOWN, IN < 0
            else:
                clamp = False
            if not clamp:
                self.i_old = i64(self.i_old + i64((p["b0"] * IN) << (31 - p["sfrb0"])))
            self.Out = i32(y)
        else:
            self.Out = 0
        self.enable_old = bool(en.Out)

    def u_RateLimiter(self, a, init, en):
        p = self.p
        IN = a.Out
        if not en.Out:
            self.Out = IN
        elif not self.enable_old:
            self.Out = init.Out
        else:
            diff = IN - self.Out
            if diff > 0:
                self.Out = i32(self.Out + p["RateUp"]) if diff > p["RateUp"] else IN
            elif diff < 0:
                self.Out = i32(self.Out - p["RateDown"]) if -diff > p["RateDown"] else IN
        self.enable_old = bool(en.Out)

    def u_Real2Int(self, a):
        with np.errstate(all="ignore"):
            tmp = f2i64(float(F32(a.Out) * F32(self.p["scale"])))
        self.Out = i32(INT32_MAX if tmp > INT32_MAX else (-INT32_MAX if tmp < -INT32_MAX else tmp))

    def u_Int2Real(self, a):
        self.Out = float(F32(F32(a.Out) * F32(self.p["scale"])))

    def u_Outport(self, a): self.Out = a.Out
    u_Outport_q31 = u_Outport_bool = u_Outport_f32 = u_Outport


class Sig:
    """Output port of a block."""
    def __init__(self, block):
        self.block = block

    @property
    def type(self):
        return self.block.out_type


# ----------------------------------------------------------------------------------------------- graph
class Graph:
    def __init__(self, name, Ts):
        self.name, self.Ts = name, float(Ts)
        self.blocks, self.inports, self.outports = [], [], []
        self._scope, self._names, self._consts, self._auto = [], set(), {}, {}

    @contextmanager
    def scope(self, name):
        self._scope.append(name)
        try:
            yield
        finally:
            self._scope.pop()

    def _name(self, base):
        prefix = "/".join(self._scope)
        n = 0
        while True:
            cand = base if n == 0 else f"{base}{n}"
            full = f"{prefix}/{cand}" if prefix else cand
            if full not in self._names:
                self._names.add(full)
                return full
            n += 1

    def add(self, kind, inputs, params=None, name=None):
        spec = SPECS[kind]
        assert len(inputs) == len(spec[2]), f"{kind} needs {len(spec[2])} inputs, got {len(inputs)}"
        for i, (s, t) in enumerate(zip(inputs, spec[2])):
            assert s is None or s.type == t, f"{kind} {name}: input {i} is {s.type}, wants {t}"
        if name is None:
            self._auto[kind] = self._auto.get(kind, 0) + 1
            name = f"{kind}{self._auto[kind]}"
        b = Block(self, kind, self._name(name), list(inputs), params or {})
        self.blocks.append(b)
        return b.out

    def inport(self, name, typ):
        assert not self._scope
        s = self.add("Inport_" + typ, [], {"ts_fact": 1.0}, name=name)
        self.inports.append(s.block)
        return s

    def outport(self, name, sig):
        assert not self._scope
        s = self.add("Outport_" + sig.type, [sig], {"ts_fact": 1.0}, name=name)
        self.outports.append(s.block)
        return s

    def const(self, v, name=None):
        v = float(v)
        key = ("/".join(self._scope), v) if name is None else None
        if key is not None and key in self._consts:
            return self._consts[key]
        s = self.add("Constant", [], {"Value": v}, name=name or "c_" + repr(v).replace("-", "m").replace(".", "p"))
        if key is not None:
            self._consts[key] = s
        return s

    def bconst(self, v, name):
        return self.add("Constant_Bool", [], {"Value": bool(v)}, name=name)

    def op(self, kind, *ins, name=None):
        return self.add(kind, list(ins), None, name=name)

    def gain(self, a, k, name=None):
        return self.add("Gain", [a], {"Gain": float(k)}, name=name)

    def sat(self, a, lo, hi, name=None):
        return self.add("Saturation", [a], {"max": float(hi), "min": float(lo)}, name=name)

    def switch(self, sel, a_if_set, b_else, thresh=0.5, name=None):
        """AutoSwitch: Out = a_if_set when sel >= thresh, else b_else (no hysteresis; 1.0 = 2^31)."""
        return self.add("AutoSwitch", [a_if_set, sel, b_else],
                        {"Thresh_up": float(thresh), "Thresh_down": float(thresh)}, name=name)

    def pi_limit(self, err, kp, ki, lo, hi, en, init, init_output=False, name=None):
        return self.add("PILimit", [err, init, hi, lo, en],
                        {"Kp": float(kp), "Ki": float(ki), "ts_fact": 1.0,
                         "initHandling": INIT_HANDLING[1 if init_output else 0]}, name=name)

    def pt1(self, a, fc, V=1.0, name=None):
        return self.add("PT1", [a], {"V": float(V), "fc": float(fc), "ts_fact": 1.0, "method": "zoh"}, name=name)

    def rate_limiter(self, a, init, en, tr, tf, name=None):
        return self.add("RateLimiter", [a, init, en], {"Tr": float(tr), "Tf": float(tf), "ts_fact": 1.0}, name=name)

    def ui(self, a, init, en, ki, name=None):
        return self.add("uI", [a, init, en], {"Ki": float(ki), "ts_fact": 1.0}, name=name)

    def delay(self, a, name=None):
        return self.add("Delay_Bool" if a.type == "bool" else "Delay", [a], {"ts_fact": 1.0}, name=name)

    def loop_cell(self, typ, name):
        """A unit-delay register (LoopBreaker): returns (cell, set_next); call set_next(sig) once."""
        cell = self.add("LoopBreaker_Bool" if typ == "bool" else "LoopBreaker", [None], name=name)

        def set_next(sig):
            assert cell.block.inputs[0] is None and sig.type == typ
            cell.block.inputs[0] = sig
        return cell, set_next

    def compile(self):
        return Runner(self)


class Runner:
    """Executes a Graph with X2C ordering semantics."""

    def __init__(self, g):
        self.g = g
        self.blocks = list(g.blocks)
        unwired = [b.name for b in self.blocks if any(s is None for s in b.inputs)]
        assert not unwired, f"unwired block inputs: {unwired}"
        self.order = self._default_order()
        self.reset()

    def _default_order(self):
        lbs = [b for b in self.blocks if b.kind in LOOP_BREAKERS]
        done = {id(b) for b in self.blocks if b.kind in LOOP_BREAKERS + SOURCE_KINDS}
        pending = [b for b in self.blocks if id(b) not in done]
        order = []
        while pending:
            nxt = []
            for b in pending:
                if all(id(s.block) in done for s in b.inputs):
                    order.append(b)
                    done.add(id(b))
                else:
                    nxt.append(b)
            if len(nxt) == len(pending):
                raise RuntimeError(f"algebraic loop (insert a LoopBreaker) among: {[b.name for b in nxt[:10]]}")
            pending = nxt
        return lbs + order

    def use_order(self, names):
        by = {b.name: b for b in self.blocks}
        self.order = [by[n] for n in names if n in by]

    def use_params(self, params):
        """Adopt the integer parameters X2C wrote ({block name: {C field: value}})."""
        by = {b.name: b for b in self.blocks}
        for name, fields in params.items():
            b = by.get(name)
            if b is None:
                continue
            keep = PARAM_FIELDS.get(b.conv_kind, ())
            c = {f: (float(F32(v)) if f == "scale" else int(v)) for f, v in fields.items() if f in keep}
            b.c_params = c or None
        self.reset()

    def reset(self):
        for b in self.blocks:
            b.reset()

    def step(self, vals):
        """vals: {inport label: value}. Returns {outport label: value}."""
        for b in self.g.inports:
            b.Out = vals[b.label]
        for b in self.order:
            b.update()
        return {b.label: b.Out for b in self.g.outports}

    def peek(self, name):
        for b in self.blocks:
            if b.name == name:
                return b.Out
        raise KeyError(name)
