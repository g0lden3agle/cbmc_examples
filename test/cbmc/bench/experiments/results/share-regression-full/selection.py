#!/usr/bin/env python3
"""E3 (overnight agent, 2026-12-18): how diff_regression.py's selection gets from regression/cbmc's .desc files to the
1007 tests run (same filters: CORE, tagged CORE minus smt-backend, SKIP_ARGS, test file exists). Output: selection.txt."""
import importlib.util
from collections import Counter
from pathlib import Path
spec = importlib.util.spec_from_file_location("dr", Path.home() / "cbmc-dyadic-upstream/tools/diff_regression.py")
dr = importlib.util.module_from_spec(spec); spec.loader.exec_module(dr)
root = Path.home() / "cbmc-bench/refine-congruence/regression/cbmc"
lv = Counter(); untagged = tagged = missing = args = sel = 0; why = Counter()
for desc in sorted(root.glob("*/*.desc")):
    first = desc.read_text(errors="replace").splitlines()[:1]
    lv[(first[0].split() or ["?"])[0] if first else "empty"] += 1
    t = dr.parse_desc(desc, True, ("smt-backend",))
    if t is None:
        continue
    if len(first[0].split()) > 1: tagged += 1
    else: untagged += 1
    if dr.SKIP_ARGS.search(t["args"]):
        args += 1; why[dr.SKIP_ARGS.search(t["args"]).group(0)] += 1
    elif not (desc.parent / t["file"]).exists(): missing += 1
    else: sel += 1
print(".desc files by level:", dict(lv))
print("eligible: untagged CORE", untagged, "+ tagged CORE without smt-backend", tagged, "=", untagged + tagged)
print("skipped: arguments pick another solver/mode", args, "; test file missing", missing, "; selected", sel)
print("skip reasons:", dict(why.most_common()))
