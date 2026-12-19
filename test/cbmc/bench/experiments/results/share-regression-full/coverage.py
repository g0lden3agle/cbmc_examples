#!/usr/bin/env python3
"""E3 follow-up (overnight agent, 2026-12-18): does --share-float-ops actually fire in the regression suite?

diff_regression.py checks exit codes only and keeps no output for passing tests. This re-runs the 1007 tests of the
three regression-*.json chunks with the same arguments plus `--share-float-ops --verbosity 8` (the
`operations shared: h of n (...)` line is printed at statistics level) and records that line per test.
Same binary, same 60 s timeout, -j2. Writes coverage.json; prints a summary.
"""
import concurrent.futures as cf
import json
import re
import shlex
import subprocess
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
LINE = re.compile(r"operations shared: (\d+) of (\d+) \(shared/total:([^)]*)\)")


def run(cbmc, t):
    cmd = [cbmc] + shlex.split(t["args"]) + ["--share-float-ops", "--verbosity", "8", t["file"]]
    try:
        p = subprocess.run(cmd, cwd=t["dir"], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=60,
                           text=True, errors="replace")
        rc, out = p.returncode, p.stdout
    except subprocess.TimeoutExpired:
        rc, out = "TO", ""
    lines = LINE.findall(out)
    return {"name": t["name"], "rc": rc, "expected_rc": t["results"]["share"]["rc"],
            "reports": [{"hits": int(h), "total": int(n), "detail": d.strip()} for h, n, d in lines]}


def main():
    tests, cbmc = [], None
    for chunk in ("a-f", "g-o", "rest"):
        d = json.loads((HERE / f"regression-{chunk}.json").read_text())
        cbmc = d["summary"]["cbmc"]
        tests += d["tests"]
    with cf.ThreadPoolExecutor(2) as ex:
        res = list(ex.map(lambda t: run(cbmc, t), tests))
    (HERE / "coverage.json").write_text(json.dumps({"cbmc": cbmc, "tests": res}, indent=1))
    reported = [r for r in res if r["reports"]]
    fired = [r for r in reported if any(x["hits"] for x in r["reports"])]
    ops = Counter()
    for r in fired:
        for x in r["reports"]:
            for op, frac in re.findall(r"(\S+) (\d+)/\d+", x["detail"]):
                ops[op] += int(frac)
    print(f"tests {len(res)}; rc differs from the E3 share run: "
          f"{sum(1 for r in res if r['rc'] != r['expected_rc'])}; with a sharing report {len(reported)}; "
          f"with >= 1 shared operation {len(fired)}")
    print("shared operations by kind (summed over tests):", dict(ops.most_common()))
    print("tests with sharing:", " ".join(r["name"] for r in fired))
    return 0


if __name__ == "__main__":
    sys.exit(main())
