#!/usr/bin/env python3
"""X5: rewrite the raw trace header (hand columns keyed by return address) into stable call-site labels.
relabel.py <binary> <raw.csv> <out.csv> <columns.txt>
hand:q31_mul@0x401234/wide#2  ->  hand:q31_mul[foc_park@foc_transforms.c:30/2].wide#2
 (function containing the call, file:line of the call via addr2line -i on return address - 1; '/k' numbers several
 call sites of the same helper on the same line in address order; '#k' is the k-th execution of that site in a trial)
model:spark.ba_c/wide -> model:spark.ba_c.wide ; in:d03_int32/v -> in:d03_int32"""
import os
import re
import subprocess
import sys
from collections import defaultdict

binary, raw, out, cols_txt = sys.argv[1:5]
with open(raw) as f:
    header = f.readline().rstrip("\n").split(",")
    rest = f.read()
pat = re.compile(r"^(hand:\w+)@(0x[0-9a-f]+)/(\w+)(#\d+)?$")
addrs = sorted({pat.match(h).group(2) for h in header if pat.match(h)}, key=lambda a: int(a, 16))
chains = {}
if addrs:
    q = [hex(int(a, 16) - 1) for a in addrs]
    res = subprocess.run(["addr2line", "-f", "-i", "-a", "-e", binary] + q, capture_output=True, text=True,
                         check=True).stdout.splitlines()
    cur = None
    i = 0
    while i < len(res):
        line = res[i]
        if re.fullmatch(r"0x[0-9a-f]+", line) and hex(int(line, 16)) in q:
            cur = addrs[q.index(hex(int(line, 16)))]
            chains[cur] = []
            i += 1
            continue
        fn, loc = line, res[i + 1]
        loc = os.path.basename(loc.split(" (")[0])
        chains[cur].append((fn, loc))
        i += 2
site_label = {}
groups = defaultdict(list)
for h in header:
    m = pat.match(h)
    if m:
        helper, a = m.group(1), m.group(2)
        fn, loc = chains[a][0]
        groups[(helper, fn, loc)].append(a)
for (helper, fn, loc), al in groups.items():
    al = sorted(set(al), key=lambda a: int(a, 16))
    for k, a in enumerate(al):
        site_label[(helper, a)] = "%s@%s%s" % (fn, loc, ("/%d" % (k + 1)) if len(al) > 1 else "")
new = []
lines = []
for h in header:
    m = pat.match(h)
    if m:
        helper, a, slot, occ = m.group(1), m.group(2), m.group(3), m.group(4) or ""
        n = "%s[%s].%s%s" % (helper, site_label[(helper, a)], slot, occ)
        lines.append("%s\t%s\t%s" % (n, a, " <- ".join("%s@%s" % c for c in chains[a])))
    else:
        base, slot = h.rsplit("/", 1)
        occ = ""
        if "#" in slot:
            slot, occ = slot.split("#")
            occ = "#" + occ
        n = base if (base.startswith("in:") and slot == "v") else "%s.%s" % (base, slot)
        n += occ
        lines.append("%s\t-\t-" % n)
    new.append(n)
assert len(set(new)) == len(new), "duplicate labels"
with open(out, "w") as f:
    f.write(",".join(new) + "\n" + rest)
with open(cols_txt, "w") as f:
    f.write("# column\treturn address\tinline chain of the call site (innermost first)\n" + "\n".join(lines) + "\n")
