#!/usr/bin/env python3
"""E7 (overnight agent, 2026-12-19): reference run vs reps 2 and 3 for every repeated cell -> table.md.
Reference sources as in run.sh. Ratios only for cells of at least 5 s."""
import json
from pathlib import Path
HERE = Path(__file__).resolve().parent
B = Path.home() / "cbmc_examples/test/cbmc/bench"
R = HERE.parent
SRC = {"D": (B / "results.json", "cbmc_examples bench/results.json, 2026-12-17, -j3, -m 2200"),
       "D-cad": (B / "results.json", "cbmc_examples bench/results.json, 2026-12-17, -j3, -m 2200"),
       "Ruc": (R / "refine-congruence/results.json", "../refine-congruence, 2026-12-17, -j2, pre-v2 prototype"),
       "Ruc-cad": (R / "ruc-cadical/results.json", "../ruc-cadical (E1), 2026-12-18, -j2, v5"),
       "Bzb": (R / "smt-solvers/results.json", "../smt-solvers, 2026-12-18, -j2")}
r2 = json.loads((HERE / "results-rep2.json").read_text())
r3 = json.loads((HERE / "results-rep3.json").read_text())
out = ["| config | proof | reference | rep 2 | rep 3 | rep 2 / rep 3 | max / min (all three) | verdicts |",
       "|---|---|---|---|---|---|---|---|"]
for c, (f, _) in SRC.items():
    ref = json.loads(f.read_text())
    for k in sorted(r2):
        p, cc = k.split("|")
        if cc != c:
            continue
        ts = [ref[k]["wall_s"], r2[k]["wall_s"], r3[k]["wall_s"]]
        v = {ref[k]["verdict"], r2[k]["verdict"], r3[k]["verdict"]}
        big = min(ts) >= 5
        out.append(f"| {c} | {p} | {ts[0]:.0f} | {ts[1]:.0f} | {ts[2]:.0f} | "
                   f"{ts[1] / ts[2]:.2f} | {max(ts) / min(ts):.2f} | {'all ✓' if v == {'SUCCESS'} else v} |"
                   if big else
                   f"| {c} | {p} | {ts[0]:.1f} | {ts[1]:.1f} | {ts[2]:.1f} | – | – | {'all ✓' if v == {'SUCCESS'} else v} |")
out.append("")
out.append("References: " + "; ".join(f"{c}: {d}" for c, (_, d) in SRC.items()) + ".")
(HERE / "table.md").write_text("\n".join(out) + "\n")
print("\n".join(out))
