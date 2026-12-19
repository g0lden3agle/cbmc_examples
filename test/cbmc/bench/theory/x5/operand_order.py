#!/usr/bin/env python3
"""X5 (helper): for every hand product (q31_mul / q31_scale / q31_wide_mul call site) whose wide value equals a model block's
wide value (Mult / Gain), report whether the operands are in the same order (hand a,b vs model in1,in2 / in,V).
operand_order.py <trace.csv>   (rows where all four operand columns are present)"""
import csv
import sys

import numpy as np

with open(sys.argv[1]) as f:
    r = csv.reader(f)
    h = next(r)
    rows = list(r)
col = {n: i for i, n in enumerate(h)}


def vec(n):
    i = col[n]
    return [row[i] for row in rows]


FIX = {str(-2**31): str(-2**31 + 1)}


def same(a, b, fix=False):
    va, vb = vec(a), vec(b)
    if fix:
        va, vb = [FIX.get(x, x) for x in va], [FIX.get(x, x) for x in vb]
    both = [(x, y) for x, y in zip(va, vb) if x != "" and y != ""]
    return len(both) > 100 and all(x == y for x, y in both)


hand = sorted({n.rsplit(".", 1)[0] for n in h if n.startswith(("hand:q31_mul", "hand:q31_scale", "hand:q31_wide_mul"))})
model = sorted({n.rsplit(".", 1)[0] for n in h if n.startswith("model:") and (n.endswith(".wide") or n.endswith(".b0_term")
               or n.endswith(".a0_term") or n.endswith(".iterm") or n.endswith(".yp"))})
for hb in hand:
    hw = hb + (".ret" if "wide_mul" in hb else ".wide")
    ha, hbb = (hb + ".a", hb + (".g" if "scale" in hb else ".b"))
    for mc in [n for n in h if n.startswith("model:") and n.rsplit(".", 1)[1] in ("wide", "b0_term", "a0_term", "iterm")]:
        if same(hw, mc):
            mb = mc.rsplit(".", 1)[0]
            ins = [mb + s for s in (".in1", ".in2")] if mb + ".in1" in col else [mb + ".in"]
            if len(ins) == 2:
                order = "same order" if same(ha, ins[0]) and same(hbb, ins[1]) else \
                        "COMMUTED" if same(ha, ins[1]) and same(hbb, ins[0]) else \
                        "same order up to the INT32_MIN fix-up" if same(ha, ins[0], 1) and same(hbb, ins[1], 1) else \
                        "COMMUTED, up to the INT32_MIN fix-up" if same(ha, ins[1], 1) and same(hbb, ins[0], 1) else \
                        "operands differ"
            else:
                order = "signal operand equal" if (same(ha, ins[0]) or same(hbb, ins[0])) else "different form"
            print("%s == %s : %s" % (hw, mc, order))
