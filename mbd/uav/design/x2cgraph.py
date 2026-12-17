"""A tiny X2C block-diagram DSL.

One Python description of a controller drives two things:

  * a float32 *reference interpreter* whose block update functions copy the X2C Free
    Float32 library sources (`$X2C_ROOT/Library/*/Controller/src/<Block>_Float32.c`, BSD) line for line,
    and whose parameter conversions copy `Library/*/Conversion/C/src/ConvFnc_<Block>_Float32.c`;
  * a Scilab script (see `xcos_emit.py`) that builds the same diagram from X2C Xcos blocks, so X2C can
    generate the C code.

Signals are `Sig` objects; arithmetic operators on them create Add/Sub/Mult/Div blocks, so
controller code reads like the book's equations while every operation is still one X2C block.

Execution order follows what the X2C transformation does (checked against generated code): every
LoopBreaker runs first (so inside a feedback loop it is a one-sample delay), then the remaining
blocks in dependency order. Once generated code exists, `Runner.use_order()` can adopt X2C's exact
order from X2C.c.
"""
from contextlib import contextmanager
import ctypes
import ctypes.util

import numpy as np

F32 = np.float32
PI_R32 = F32(np.pi)
TWO_PI_R32 = F32(2.0) * PI_R32
FLT_MAX = np.finfo(np.float32).max
FLT_EPSILON = np.finfo(np.float32).eps


# ---------------------------------------------------------------------------------------------- blocks
# Each spec: X2C library, Xcos interface function, number of inputs, mask-parameter names (in exprs
# order), and whether the block takes a clock (event) input in Xcos.
SPECS = {
    #  kind          lib        nin  mask params                                  clock
    "Add":         ("Math",    2,   [],                                          False),
    "Sub":         ("Math",    2,   [],                                          False),
    "Mult":        ("Math",    2,   [],                                          False),
    "Div":         ("Math",    2,   [],                                          False),
    "Negation":    ("Math",    1,   [],                                          False),
    "Abs":         ("Math",    1,   [],                                          False),
    "Sqrt":        ("Math",    1,   [],                                          False),
    "Sin":         ("Math",    1,   [],                                          False),
    "Cos":         ("Math",    1,   [],                                          False),
    "Asin":        ("Math",    1,   [],                                          False),
    "Atan2":       ("Math",    2,   [],                                          False),
    "uAdd":        ("Math",    2,   [],                                          False),
    "uSub":        ("Math",    2,   [],                                          False),
    "Gain":        ("General", 1,   ["Gain"],                                    False),
    "Constant":    ("General", 0,   ["Value"],                                   False),
    "Saturation":  ("General", 1,   ["max", "min"],                              False),
    "Maximum":     ("General", 2,   [],                                          False),
    "Minimum":     ("General", 2,   [],                                          False),
    "AutoSwitch":  ("General", 3,   ["Thresh_up", "Thresh_down"],                False),
    "LoopBreaker": ("General", 1,   [],                                          False),
    "TF1":         ("Control", 1,   ["b1", "b0", "a0", "ts_fact"],               True),
    "PILimit":     ("Control", 5,   ["Kp", "Ki", "initHandling", "ts_fact"],     True),
    "Inport":      ("General", 0,   ["ts_fact"],                                 True),
    "Outport":     ("General", 1,   ["ts_fact"],                                 True),
}
INIT_HANDLING = {0: "initialize integral", 1: "initialize output"}


# sinf/cosf/asinf/atan2f are not correctly rounded and implementations differ in the last bit (numpy's
# SIMD float32 sin vs glibc's sinf, for one), so call the C library the generated code links against.
# sqrtf and fmodf are exact by IEEE 754, numpy is fine for those.
_LIBM = ctypes.CDLL(ctypes.util.find_library("m"))
for _fn, _n in (("sinf", 1), ("cosf", 1), ("asinf", 1), ("atan2f", 2)):
    getattr(_LIBM, _fn).restype = ctypes.c_float
    getattr(_LIBM, _fn).argtypes = [ctypes.c_float] * _n
sinf, cosf, asinf, atan2f = _LIBM.sinf, _LIBM.cosf, _LIBM.asinf, _LIBM.atan2f


def _wrap_pi(x):
    """uAdd/uSub_Float32 output wrapping (non-union-pointer branch, uses fmodf)."""
    if x >= PI_R32:
        x = F32(np.fmod(x, TWO_PI_R32))
        if x >= PI_R32:
            x = F32(x - TWO_PI_R32)
    elif x < -PI_R32:
        x = F32(np.fmod(x, TWO_PI_R32))
        if x < -PI_R32:
            x = F32(x + TWO_PI_R32)
    return x


# X2C.c struct field -> Block attribute, for parameters loaded back from generated code (see use_params)
C_FIELDS = {("Constant", "K"): "Out", ("Gain", "V"): "V", ("PILimit", "b0"): "b0", ("PILimit", "b1"): "b1",
            ("TF1", "b0"): "tb0", ("TF1", "b1"): "tb1", ("TF1", "a0"): "ta0",
            ("Saturation", "max"): "max", ("Saturation", "min"): "min",
            ("AutoSwitch", "Thresh_up"): "up", ("AutoSwitch", "Thresh_down"): "down"}


class Block:
    def __init__(self, graph, kind, name, inputs, params, impl="Float32"):
        self.g, self.kind, self.name, self.inputs, self.params, self.impl = graph, kind, name, inputs, params, impl
        self.scope = name.rsplit("/", 1)[0] if "/" in name else ""
        self.label = name.rsplit("/", 1)[-1]
        self.out = Sig(self)
        self.reset()

    # -- state, mirroring <Block>_Float32_Init()
    def reset(self):
        self.Out = F32(0.0)
        self.in_old = F32(0.0)
        self.i_old = F32(0.0)
        self.enable_old = False
        self.status = 2                      # AutoSwitch: STATUS = &IN3
        k, p = self.kind, self.params
        if k == "Constant":
            self.Out = p["Value"] if self.impl == "Bool" else F32(p["Value"])
        elif k == "PILimit":                 # ConvFnc_PILimit_Float32.c (zoh)
            self.b0 = F32(p["Ki"] * self.g.Ts * p.get("ts_fact", 1.0))
            self.b1 = F32(p["Kp"])
        elif k == "TF1":
            self.tb1, self.tb0, self.ta0 = F32(p["b1"]), F32(p["b0"]), F32(p["a0"])
        elif k == "Gain":
            self.V = F32(p["Gain"])
        elif k == "Saturation":
            self.max, self.min = F32(p["max"]), F32(p["min"])
        elif k == "AutoSwitch":
            self.up, self.down = F32(p["Thresh_up"]), F32(p["Thresh_down"])
        for field, v in getattr(self, "c_params", {}).items():   # values as written into X2C.c
            setattr(self, C_FIELDS[(k, field)], v)

    # -- <Block>_Float32_Update()
    def update(self, u):
        k = self.kind
        if k == "Add":
            self.Out = F32(u[0] + u[1])
        elif k == "Sub":
            self.Out = F32(u[0] - u[1])
        elif k == "Mult":
            self.Out = F32(u[0] * u[1])
        elif k == "Div":
            if u[1] == F32(0.0):
                self.Out = F32(FLT_MAX) if u[0] > 0 else (F32(-FLT_MAX) if u[0] < 0 else F32(0.0))
            else:
                self.Out = F32(u[0] / u[1])
        elif k == "Negation":
            self.Out = F32(-u[0])
        elif k == "Abs":
            self.Out = F32(abs(u[0]))
        elif k == "Sqrt":
            self.Out = F32(np.sqrt(F32(abs(u[0]))))
        elif k == "Sin":
            self.Out = F32(sinf(u[0]))
        elif k == "Cos":
            self.Out = F32(cosf(u[0]))
        elif k == "Asin":
            self.Out = F32(asinf(u[0]))
        elif k == "Atan2":
            self.Out = F32(atan2f(u[0], u[1]))
        elif k == "uAdd":
            self.Out = _wrap_pi(F32(u[0] + u[1]))
        elif k == "uSub":
            self.Out = _wrap_pi(F32(u[0] - u[1]))
        elif k == "Gain":
            self.Out = F32(u[0] * self.V)
        elif k == "Constant":
            pass
        elif k == "Saturation":
            y = u[0]
            self.Out = self.max if y > self.max else (self.min if y < self.min else F32(y))
        elif k == "Maximum":
            self.Out = u[0] if u[0] >= u[1] else u[1]
        elif k == "Minimum":
            self.Out = u[0] if u[0] <= u[1] else u[1]
        elif k == "AutoSwitch":
            if u[1] >= self.up:
                self.status = 0
            elif u[1] < self.down:
                self.status = 2
            self.Out = F32(u[self.status])
        elif k == "LoopBreaker":
            self.Out = F32(u[0])
        elif k == "TF1":
            t = F32(self.tb0 * self.in_old)
            t = F32(t + F32(self.tb1 * u[0]))
            t = F32(t - F32(self.ta0 * self.Out))
            self.in_old = F32(u[0])
            self.Out = t
        elif k == "PILimit":
            self._pi_limit(*u)
        elif k == "Outport":
            self.Out = F32(u[0])
        else:
            raise NotImplementedError(k)

    def _pi_limit(self, IN, INIT, LIMIT_UP, LIMIT_DOWN, ENABLE):
        """PILimit_Float32_Update, verbatim structure."""
        if ENABLE:
            yp = F32(self.b1 * IN)
            if not self.enable_old:
                if self.params["initHandling"] == 0:
                    self.i_old = F32(INIT)
                    y = F32(yp + self.i_old)
                elif self.params["initHandling"] == 1:
                    y = LIMIT_UP if INIT > LIMIT_UP else (LIMIT_DOWN if INIT < LIMIT_DOWN else F32(INIT))
                    self.i_old = F32(y - yp) if abs(self.b0) > FLT_EPSILON else F32(0.0)
                else:
                    y = F32(0.0)
            else:
                y = F32(yp + self.i_old)
            if y > LIMIT_UP:
                y = F32(LIMIT_UP)
                clamp = IN > 0
            elif y < LIMIT_DOWN:
                y = F32(LIMIT_DOWN)
                clamp = IN < 0
            else:
                clamp = False
            if not clamp:
                self.i_old = F32(self.i_old + F32(self.b0 * IN))
            self.Out = F32(y)
        else:
            self.Out = F32(0.0)
        self.enable_old = bool(ENABLE)


class Sig:
    """Output port of a block. Arithmetic creates blocks in the same scope as the expression."""
    def __init__(self, block):
        self.block = block

    @property
    def g(self):
        return self.block.g

    def _c(self, x):
        return x if isinstance(x, Sig) else self.g.const(x)

    def __add__(self, o): return self.g.add(self, self._c(o))
    def __radd__(self, o): return self.g.add(self._c(o), self)
    def __sub__(self, o): return self.g.sub(self, self._c(o))
    def __rsub__(self, o): return self.g.sub(self._c(o), self)
    def __neg__(self): return self.g.neg(self)

    def __mul__(self, o):
        return self.g.gain(self, o) if not isinstance(o, Sig) else self.g.mul(self, o)

    def __rmul__(self, o):
        return self.g.gain(self, o) if not isinstance(o, Sig) else self.g.mul(o, self)

    def __truediv__(self, o):
        return self.g.gain(self, 1.0 / o) if not isinstance(o, Sig) else self.g.div(self, o)

    def __rtruediv__(self, o): return self.g.div(self._c(o), self)


# ----------------------------------------------------------------------------------------------- graph
class Graph:
    def __init__(self, name, Ts):
        self.name, self.Ts = name, float(Ts)
        self.blocks, self.inports, self.outports = [], [], []
        self._scope = []
        self._names = set()
        self._consts = {}
        self._auto = {}

    # -- naming / scopes ---------------------------------------------------------------------------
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

    def _add(self, kind, inputs, params=None, name=None, impl="Float32"):
        if kind not in SPECS:
            raise KeyError(kind)
        nin = SPECS[kind][1]
        assert len(inputs) == nin, f"{kind} needs {nin} inputs, got {len(inputs)}"
        if name is None:
            self._auto[kind] = self._auto.get(kind, 0) + 1
            name = f"{kind}{self._auto[kind]}"
        b = Block(self, kind, self._name(name), list(inputs), params or {}, impl)
        self.blocks.append(b)
        return b.out

    # -- I/O ---------------------------------------------------------------------------------------
    def inport(self, name):
        assert not self._scope, "inports live at the top level"
        s = self._add("Inport", [], {"ts_fact": 1.0}, name=name, impl="float32")
        self.inports.append(s.block)
        return s

    def outport(self, name, sig):
        assert not self._scope, "outports live at the top level"
        s = self._add("Outport", [sig], {"ts_fact": 1.0}, name=name, impl="float32")
        self.outports.append(s.block)
        return s

    # -- primitives (one X2C block each) -----------------------------------------------------------
    def const(self, v, name=None):
        v = float(v)
        key = ("/".join(self._scope), v) if name is None else None
        if key is not None and key in self._consts:
            return self._consts[key]
        s = self._add("Constant", [], {"Value": v}, name=name or _const_name(v))
        if key is not None:
            self._consts[key] = s
        return s

    def true(self):
        key = ("/".join(self._scope), "true")
        if key not in self._consts:
            self._consts[key] = self._add("Constant", [], {"Value": True}, name="enable", impl="Bool")
        return self._consts[key]

    def add(self, a, b, name=None): return self._add("Add", [a, b], name=name)
    def sub(self, a, b, name=None): return self._add("Sub", [a, b], name=name)
    def mul(self, a, b, name=None): return self._add("Mult", [a, b], name=name)
    def div(self, a, b, name=None): return self._add("Div", [a, b], name=name)
    def neg(self, a, name=None): return self._add("Negation", [a], name=name)
    def abs(self, a, name=None): return self._add("Abs", [a], name=name)
    def sqrt(self, a, name=None): return self._add("Sqrt", [a], name=name)
    def sin(self, a, name=None): return self._add("Sin", [a], name=name)
    def cos(self, a, name=None): return self._add("Cos", [a], name=name)
    def asin(self, a, name=None): return self._add("Asin", [a], name=name)
    def atan2(self, y, x, name=None): return self._add("Atan2", [y, x], name=name)
    def uadd(self, a, b, name=None): return self._add("uAdd", [a, b], name=name)
    def usub(self, a, b, name=None): return self._add("uSub", [a, b], name=name)
    def maximum(self, a, b, name=None): return self._add("Maximum", [a, b], name=name)
    def minimum(self, a, b, name=None): return self._add("Minimum", [a, b], name=name)
    def loop(self, a, name=None): return self._add("LoopBreaker", [a], name=name)

    def gain(self, a, k, name=None):
        return self._add("Gain", [a], {"Gain": float(k)}, name=name)

    def sat(self, a, lo, hi, name=None):
        return self._add("Saturation", [a], {"max": float(hi), "min": float(lo)}, name=name)

    def switch(self, sel, a_if_set, b_else, thresh=0.5, name=None):
        """AutoSwitch: Out = a_if_set when sel >= thresh, else b_else (no hysteresis)."""
        return self._add("AutoSwitch", [a_if_set, sel, b_else],
                         {"Thresh_up": float(thresh), "Thresh_down": float(thresh)}, name=name)

    def tf1(self, u, b1, b0, a0, name=None):
        """TF1: Y/U = (b1 z + b0) / (z + a0)."""
        return self._add("TF1", [u], {"b1": float(b1), "b0": float(b0), "a0": float(a0), "ts_fact": 1.0},
                         name=name)

    def pi_limit(self, err, kp, ki, lo, hi, init=0.0, init_output=False, name=None):
        lo, hi, init = (x if isinstance(x, Sig) else self.const(x) for x in (lo, hi, init))
        return self._add("PILimit", [err, init, hi, lo, self.true()],
                         {"Kp": float(kp), "Ki": float(ki), "initHandling": 1 if init_output else 0,
                          "ts_fact": 1.0}, name=name)

    # -- helpers built from primitives -------------------------------------------------------------
    def atan(self, x, name=None):
        return self.atan2(x, self.const(1.0), name=name)

    def wrap(self, x, name=None):
        """Wrap to [-pi, pi) with uSub(x, 0)."""
        return self.usub(x, self.const(0.0), name=name)

    def first_sample(self):
        """1.0 on the first update after init, 0.0 afterwards (LoopBreaker of a constant 1)."""
        key = ("/".join(self._scope), "first")
        if key not in self._consts:
            # A Constant's Out is set in Init, so a LoopBreaker reading it directly is already 1 on the
            # first update. Routing through a Gain (computed after the LoopBreaker) gives 0 then 1.
            one = self.gain(self.const(1.0), 1.0, name="one")
            lb = self.loop(one, name="started")
            self._consts[key] = self.sub(self.const(1.0), lb, name="first")
        return self._consts[key]

    def state(self, name):
        """A unit-delay register (LoopBreaker). Returns (prev, set_next); call set_next(sig) once."""
        cell = self._add("LoopBreaker", [None], name=name)

        def set_next(sig):
            assert cell.block.inputs[0] is None, f"{cell.block.name} already wired"
            if sig.block.kind in ("Inport", "Constant"):
                # Inports are written before X2C_Update and Constants in Init, so a LoopBreaker reading
                # one directly sees the *current* value. A Gain (updated after the LoopBreakers) makes
                # the register a true one-sample delay.
                sig = self.gain(sig, 1.0, name=cell.block.label + "_in")
            cell.block.inputs[0] = sig
        return cell, set_next

    def lpf(self, u, alpha, name="lpf"):
        """Book eq. (8.3) alpha filter, y_k = a*y_{k-1} + (1-a)*u_k, initialised to u on the first sample."""
        prev, set_next = self.state(name + "_z")
        filt = self.add(self.gain(prev, alpha, name=name + "_a"), self.gain(u, 1.0 - alpha, name=name + "_b"),
                        name=name + "_mix")
        y = self.switch(self.first_sample(), u, filt, name=name)
        set_next(y)
        return y

    def lpf_angle(self, u, alpha, name="lpfa"):
        """Alpha filter on an angle: y_k = wrap(y_{k-1} + (1-a)*wrap(u_k - y_{k-1}))."""
        prev, set_next = self.state(name + "_z")
        err = self.usub(u, prev, name=name + "_err")
        filt = self.uadd(prev, self.gain(err, 1.0 - alpha), name=name + "_mix")
        y = self.switch(self.first_sample(), self.wrap(u), filt, name=name)
        set_next(y)
        return y

    # -- execution ---------------------------------------------------------------------------------
    def compile(self):
        return Runner(self)


def _const_name(v):
    return "c_" + repr(float(v)).replace("-", "m").replace(".", "p").replace("+", "")


class Runner:
    """Executes a Graph with X2C ordering semantics."""

    def __init__(self, g):
        self.g = g
        self.blocks = list(g.blocks)
        unwired = [b.name for b in self.blocks if any(s is None for s in b.inputs)]
        assert not unwired, f"unwired block inputs: {unwired}"
        self.order = self._default_order()
        self.in_index = {b.label: i for i, b in enumerate(g.inports)}
        self.out_names = [b.label for b in g.outports]
        self.reset()

    def _default_order(self):
        lbs = [b for b in self.blocks if b.kind == "LoopBreaker"]
        rest = [b for b in self.blocks if b.kind not in ("LoopBreaker", "Inport", "Constant")]
        done = {id(b) for b in self.blocks if b.kind in ("LoopBreaker", "Inport", "Constant")}
        order = []
        pending = list(rest)
        while pending:
            progressed = False
            nxt = []
            for b in pending:
                if all(id(s.block) in done for s in b.inputs):
                    order.append(b)
                    done.add(id(b))
                    progressed = True
                else:
                    nxt.append(b)
            if not progressed:
                names = [b.name for b in nxt[:10]]
                raise RuntimeError(f"algebraic loop (insert a LoopBreaker) among: {names}")
            pending = nxt
        return lbs + order

    def use_order(self, names):
        """Adopt an explicit block order (e.g. parsed from generated X2C.c)."""
        by = {b.name: b for b in self.blocks}
        self.order = [by[n] for n in names if n in by]

    def use_params(self, params):
        """Adopt the parameter values the code generator actually wrote ({block name: {C field: value}}).
        X2C prints coefficients with 6 significant digits, so these differ from the design values in the
        last bits; using them keeps this reference bit-identical to the generated C."""
        by = {b.name: b for b in self.blocks}
        for name, fields in params.items():
            b = by[name]
            b.c_params = {f: (v if b.impl == "Bool" else F32(v)) for f, v in fields.items()
                          if (b.kind, f) in C_FIELDS}
        self.reset()

    def reset(self):
        for b in self.blocks:
            b.reset()

    def step(self, inputs):
        """inputs: sequence in inport order (or dict by name). Returns np.float32 array in outport order."""
        if isinstance(inputs, dict):
            for b in self.g.inports:
                b.Out = F32(inputs.get(b.label, 0.0))
        else:
            for b, v in zip(self.g.inports, inputs):
                b.Out = F32(v)
        for b in self.order:
            b.update([s.block.Out for s in b.inputs])
        return np.array([b.Out for b in self.g.outports], dtype=np.float32)

    def peek(self, name):
        for b in self.blocks:
            if b.name == name:
                return b.Out
        raise KeyError(name)
