#!/usr/bin/env python3
"""Differential check of cbmc solver options on upstream regression tests.

For every CORE test.desc under the given regression directories, run the test's
own command line once per variant (extra flags appended) and compare the exit
codes (0 = success, 10 = verification failed, others = error) with each other
and with the EXIT=<n> the test expects. Tests whose arguments pick another
solver or output mode are skipped.

  tools/diff_regression.py --cbmc BIN --root REGRESSION_DIR --dirs-regex RE \
      --variant default= --variant R=--refine-arithmetic \
      --variant Rc="--refine-arithmetic --refine-congruence" -o out.json
"""
import argparse
import concurrent.futures as cf
import json
import os
import re
import shlex
import subprocess
import time
from pathlib import Path

SKIP_ARGS = re.compile(
    r"--(smt1|smt2|z3|cvc[45]?|cvc5|bitwuzla|boolector|mathsat|yices|cprover-smt2|"
    r"incremental-smt2-solver|external-smt2-solver|external-sat-solver|dimacs|outfile|"
    r"refine|show-|cover|symex-driven|graphml|json-ui|xml-ui|dump-c|program-only|"
    r"validate-|paths|incremental-loop|unwinding-assertions-only)")


def parse_desc(desc: Path, tagged=False, exclude_tags=()):
    lines = desc.read_text(errors="replace").splitlines()
    if len(lines) < 3:
        return None
    level = lines[0].split()
    if not level or level[0] != "CORE":
        return None
    if len(level) > 1 and (not tagged or set(level[1:]) & set(exclude_tags)):
        return None
    exit_code = None
    for l in lines[3:]:
        m = re.match(r"\^EXIT=(\d+)\$", l.strip())
        if m:
            exit_code = int(m.group(1))
            break
    return {"file": lines[1].strip(), "args": lines[2].strip(), "expected_exit": exit_code}


def run(cbmc, test_dir, t, flags, timeout):
    cmd = [cbmc] + shlex.split(t["args"]) + flags + [t["file"]]
    t0 = time.monotonic()
    try:
        p = subprocess.run(cmd, cwd=test_dir, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                           timeout=timeout, text=True, errors="replace")
        rc = p.returncode
        tail = p.stdout[-400:]
    except subprocess.TimeoutExpired:
        rc, tail = "TO", ""
    return {"rc": rc, "s": round(time.monotonic() - t0, 2), "tail": tail if rc not in (0, 10) else ""}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--cbmc", required=True)
    ap.add_argument("--root", required=True, help="regression/cbmc directory")
    ap.add_argument("--dirs-regex", default=".", help="only test directories matching this")
    ap.add_argument("--variant", action="append", required=True, help="NAME=flags")
    ap.add_argument("-t", "--timeout", type=float, default=60)
    ap.add_argument("-j", "--jobs", type=int, default=2)
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("--include-tagged-core", action="store_true",
                    help="also run CORE tests with tags (first line 'CORE <tags>'); by default only "
                         "untagged CORE tests run (the behaviour of every run before 2026-12-18 20:40)")
    ap.add_argument("--exclude-tag", action="append", default=[],
                    help="with --include-tagged-core: skip tests carrying this tag (repeatable); "
                         "regression/cbmc's default 'make test' excludes smt-backend")
    a = ap.parse_args()

    variants = []
    for v in a.variant:
        name, _, flags = v.partition("=")
        variants.append((name, shlex.split(flags)))

    root = Path(a.root)
    tests = []
    for desc in sorted(root.glob("*/*.desc")):
        if not re.search(a.dirs_regex, desc.parent.name, re.I):
            continue
        t = parse_desc(desc, a.include_tagged_core, a.exclude_tag)
        if t is None or SKIP_ARGS.search(t["args"]) or not (desc.parent / t["file"]).exists():
            continue
        t["name"] = f"{desc.parent.name}/{desc.name}"
        t["dir"] = str(desc.parent)
        tests.append(t)

    jobs = [(t, n, f) for t in tests for (n, f) in variants]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        futs = {ex.submit(run, a.cbmc, t["dir"], t, f, a.timeout): (t, n) for (t, n, f) in jobs}
        for fut in cf.as_completed(futs):
            t, n = futs[fut]
            t.setdefault("results", {})[n] = fut.result()

    names = [n for n, _ in variants]
    disagree, unexpected = [], []
    for t in tests:
        rcs = [t["results"][n]["rc"] for n in names]
        decided = [r for r in rcs if r in (0, 10)]
        if len(set(decided)) > 1:
            disagree.append(t["name"])
        for n in names:
            r = t["results"][n]["rc"]
            if t["expected_exit"] is not None and r in (0, 10) and r != t["expected_exit"]:
                unexpected.append(f"{t['name']} [{n}]")
    summary = {
        "cbmc": a.cbmc, "root": str(root), "dirs_regex": a.dirs_regex, "variants": dict(variants),
        "timeout_s": a.timeout, "include_tagged_core": a.include_tagged_core,
        "exclude_tags": a.exclude_tag, "tests": len(tests), "date": time.strftime("%Y-%m-%d %H:%M:%S"),
        "verdict_disagreements": disagree, "unexpected_vs_desc": unexpected,
        "per_variant": {n: {
            "pass_as_expected": sum(1 for t in tests if t["results"][n]["rc"] == t["expected_exit"]),
            "timeouts": sum(1 for t in tests if t["results"][n]["rc"] == "TO"),
            "errors": sum(1 for t in tests if t["results"][n]["rc"] not in (0, 10, "TO")),
            "total_s": round(sum(t["results"][n]["s"] for t in tests), 1)} for n in names},
    }
    Path(a.out).write_text(json.dumps({"summary": summary, "tests": tests}, indent=1))
    print(json.dumps(summary, indent=1))


if __name__ == "__main__":
    main()
