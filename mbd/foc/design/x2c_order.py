"""Recover X2C's block execution order from generated X2C.c, as x2cgraph block names.

X2C_Update_1() calls <Type>_<impl>_Update(&x2cModel.blocks.s<scope>...s<scope>.b<label>) in the order the
generated controller runs them. Mapping those struct paths back to graph names ("est/ekf/P11_z") lets the
Python reference (x2cgraph.Runner) execute in exactly the same order as the C code.
"""
import re

INIT = re.compile(r"^\s*x2cModel\.blocks\.((?:s\w+\.)*)b(\w+)\.(\w+) = (-?[0-9.]+(?:[eE][-+]?\d+)?)f?u?;", re.M)

CALL = re.compile(r"^\s*\w+_Update\(&x2cModel\.blocks\.((?:s\w+\.)*)b(\w+)\);", re.M)


def order_from_x2c(x2c_c_path, graph):
    src = open(x2c_c_path).read()
    body = src[src.index("void X2C_Update_1(void)"):]
    body = body[:body.index("\n}")]
    names = []
    for scopes, label in CALL.findall(body):
        path = [s[1:] for s in scopes.split(".") if s]
        names.append("/".join(path + [label]))
    by = {b.name for b in graph.blocks}
    missing = [n for n in names if n not in by]
    if missing:
        raise RuntimeError(f"X2C.c blocks not in the graph (regenerate the code?): {missing[:8]}")
    # every block with dynamics/arithmetics must appear; Inports are written by the caller, Constants are set in
    # Init, Outports are pointers to their source's output, so those have no Update call
    skipped = {"Inport_q31", "Inport_bool", "Inport_f32", "Constant", "Constant_Bool",
               "Outport_q31", "Outport_bool", "Outport_f32"}
    absent = [b.name for b in graph.blocks if b.kind not in skipped and b.name not in set(names)]
    if absent:
        raise RuntimeError(f"graph blocks missing from X2C_Update_1 (stale generated code?): {absent[:8]}")
    return names + [b.name for b in graph.blocks if b.kind.startswith("Outport")]


def params_from_x2c(x2c_c_path):
    """{block name: {C field: value}} for every numeric assignment in X2C_Init()."""
    src = open(x2c_c_path).read()
    body = src[src.index("void X2C_Init(void)"):]
    body = body[:body.index("\n}")]
    out = {}
    for scopes, label, field, val in INIT.findall(body):
        name = "/".join([s[1:] for s in scopes.split(".") if s] + [label])
        out.setdefault(name, {})[field] = float(val)
    return out


if __name__ == "__main__":
    import os
    import foc_ctrl
    here = os.path.dirname(os.path.abspath(__file__))
    g, _ = foc_ctrl.build()
    order = order_from_x2c(os.path.join(here, "..", "generated", "X2C.c"), g)
    r = g.compile()
    default = [b.name for b in r.order]
    print(f"{len(order)} blocks from X2C.c; first 5: {order[:5]}")
    print("same order as the default topological order:", order == default)
