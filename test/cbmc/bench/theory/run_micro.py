#!/usr/bin/env python3
"""Micro-test runner for the change-of-basis experiments (~/change-of-bases-theory/cbmc-experiment-plan.md, 1.2).

Runs every selected micro-test (a .c file with a regression-style .desc next to it, e.g. the fork's
regression/cbmc/basis_experiments/) under every selected run_bench.py configuration, with a wall-clock timeout and an
address-space limit, and records the verdict, the expected verdict (from the .desc), CBMC's solver time, the CNF size
before the first SAT call, the --refine-dyadic statistics line and the experiments' telemetry lines.

The cbmc arguments are the .desc's argument line with every experiment / refinement flag removed, plus the
configuration's flags. So a .desc that pins --polynorm still runs as a baseline under XA or XD.

Usage:
  run_micro.py -d ~/cbmc-exp/regression/cbmc/basis_experiments -c XA,XA-poly,XD,XD-poly,Bzb -o out/x1 [-t 120] [-j 2]
  run_micro.py ... -k 'mul_comm*,distrib*'
"""

import argparse
import concurrent.futures
import fnmatch
import json
import os
import re
import resource
import signal
import subprocess
import sys
import threading
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import run_bench  # noqa: E402  (config table and log parser)

# flags a .desc may pin that belong to the configuration, not to the test
CONFIG_FLAGS = {"--polynorm", "--polynorm-shifts", "--dyadic-lsb-cells", "--dyadic-class-lemmas", "--refine-dyadic",
                "--refine-arithmetic", "--share-float-ops", "--refine-congruence", "--dyadic-lazy-commutative", "--polynorm-debug"}
CONFIG_FLAGS_WITH_ARG = {"--dyadic-dump-witnesses", "--sat-solver"}


def read_desc(desc):
    lines = desc.read_text().splitlines()
    tags, src, args = lines[0].split(), lines[1].strip(), lines[2].split() if len(lines) > 2 else []
    expect = None
    for ln in lines[3:]:
        if ln.strip() == "^VERIFICATION SUCCESSFUL$":
            expect = "SUCCESS"
        elif ln.strip() == "^VERIFICATION FAILED$":
            expect = "FAILED"
        elif ln.strip() == "--":
            break
    out, skip = [], False
    for a in args:
        if skip:
            skip = False
            continue
        if a in CONFIG_FLAGS:
            continue
        if a in CONFIG_FLAGS_WITH_ARG:
            skip = True
            continue
        out.append(a)
    return tags, src, out, expect


def run_one(test_dir, desc, cfg_name, cfg, timeout, logdir, mem_mb):
    exe, flags, _ = cfg
    tags, src, args, expect = read_desc(desc)
    name = desc.stem
    log = logdir / name / f"{cfg_name}.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    cmd = ["/usr/bin/time", "-f", "BENCH_TIME %e %M", exe, str(test_dir / src)] + args + flags + ["--verbosity", "8"]
    t0 = time.monotonic()
    with open(log, "w") as fh:
        fh.write("# " + " ".join(cmd) + "\n")
        fh.flush()

        def limit():
            os.setsid()
            if mem_mb:
                resource.setrlimit(resource.RLIMIT_AS, (mem_mb << 20, mem_mb << 20))
        proc = subprocess.Popen(cmd, stdout=fh, stderr=subprocess.STDOUT, preexec_fn=limit, cwd=str(test_dir))
        try:
            rc = proc.wait(timeout=timeout)
            timed_out = False
        except subprocess.TimeoutExpired:
            os.killpg(proc.pid, signal.SIGKILL)
            proc.wait()
            rc, timed_out = None, True
    wall = time.monotonic() - t0
    text = log.read_text(errors="replace")
    rec = {"test": name, "config": cfg_name, "binary": exe, "flags": flags, "args": args, "expect": expect,
           "tags": tags, "timeout_s": timeout, "wall_s": round(wall, 2), "rc": rc, "mem_limit_mb": mem_mb,
           "date": time.strftime("%Y-%m-%d %H:%M:%S"), "log": str(log)}
    rec.update(run_bench.parse_log(text))
    m = re.search(r"BENCH_TIME ([0-9.]+) ([0-9]+)", text)
    if m:
        rec["max_rss_mb"] = round(int(m.group(2)) / 1024, 1)
    if timed_out:
        rec["verdict"] = "TIMEOUT"
    elif "verdict" not in rec:
        oom = any(s in text for s in ("bad_alloc", "Out of memory", "out of memory", "memory exhausted"))
        if "terminated by signal 9" in text:
            oom, rec["killed_by_system_oom"] = True, True
        rec["verdict"] = "OOM" if oom else "ERROR"
    if rec["verdict"] in ("SUCCESS", "FAILED") and expect:
        rec["as_expected"] = rec["verdict"] == expect
    return rec


def cell(r):
    if r is None:
        return ""
    v = r["verdict"]
    if v == "TIMEOUT":
        return f"TO {int(r['timeout_s'])}s"
    s = {"SUCCESS": "✓", "FAILED": "✗"}.get(v, v)
    if r.get("as_expected") is False:
        s += " **UNEXPECTED**"
    s += f" {r['wall_s']:.1f}s"
    if r.get("first_cnf"):
        s += f" ({r['first_cnf'][0]}/{r['first_cnf'][1]})"
    return s


def write_md(results, path, order):
    tests = sorted({r["test"] for r in results.values()})
    cfgs = [c for c in order if any(r["config"] == c for r in results.values())]
    lines = ["# Micro-tests", "",
             "Generated by bench/theory/run_micro.py. Cell: verdict (✓ SUCCESS, ✗ FAILED, TO timeout), wall time, "
             "(variables/clauses before the first SAT call). **UNEXPECTED** = verdict differs from the .desc.", "",
             "| test | expect | " + " | ".join(cfgs) + " |", "|---|---|" + "---|" * len(cfgs)]
    for t in tests:
        exp = next((r.get("expect") for r in results.values() if r["test"] == t), "")
        lines.append(f"| {t} | {exp} | " + " | ".join(cell(results.get(f"{t}|{c}")) for c in cfgs) + " |")
    stats = [(k, r["exp_stats"]) for k, r in sorted(results.items()) if r.get("exp_stats")]
    if stats:
        lines += ["", "## Telemetry", ""] + [f"- `{k}`: " + "; ".join(f"`{s}`" for s in v) for k, v in stats]
    dy = [(k, r["dyadic_stats"]) for k, r in sorted(results.items()) if r.get("dyadic_stats")]
    if dy:
        lines += ["", "## Dyadic statistics", ""] + [f"- `{k}`: `{s}`" for k, s in dy]
    path.write_text("\n".join(lines) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-d", "--dir", required=True, help="folder with the .c/.desc micro-tests")
    ap.add_argument("-k", "--tests", default="*", help="comma-separated globs over the .desc stems")
    ap.add_argument("-c", "--configs", required=True)
    ap.add_argument("-t", "--timeout", type=float, default=120)
    ap.add_argument("-j", "--jobs", type=int, default=2)
    ap.add_argument("-m", "--mem-limit-mb", type=int, default=2000)
    ap.add_argument("-o", "--out", required=True, help="output folder: results.json, results.md, logs/")
    ap.add_argument("--skip-existing", action="store_true")
    a = ap.parse_args()

    table = run_bench.configs()
    names = [c.strip() for c in a.configs.split(",") if c.strip()]
    for c in names:
        if c not in table:
            sys.exit(f"unknown config {c}")
        if not Path(table[c][0]).exists():
            sys.exit(f"config {c}: binary {table[c][0]} not found")
    test_dir = Path(a.dir).expanduser().resolve()
    globs = [g.strip() for g in a.tests.split(",")]
    descs = sorted(d for d in test_dir.glob("*.desc") if any(fnmatch.fnmatch(d.stem, g) for g in globs))
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    rj = out / "results.json"
    results = json.loads(rj.read_text()) if rj.exists() else {}
    lock = threading.Lock()
    jobs = [(d, c) for d in descs for c in names if not (a.skip_existing and f"{d.stem}|{c}" in results)]
    print(f"{len(jobs)} runs, timeout {a.timeout:.0f}s, -j{a.jobs}", flush=True)

    def task(dc):
        d, c = dc
        rec = run_one(test_dir, d, c, table[c], a.timeout, out / "logs", a.mem_limit_mb)
        with lock:
            results[f"{d.stem}|{c}"] = rec
            rj.write_text(json.dumps(results, indent=1, sort_keys=True))
            write_md(results, out / "results.md", list(table.keys()))
            print(f"{d.stem:28s} {c:8s} {cell(rec)}", flush=True)

    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for f in concurrent.futures.as_completed([ex.submit(task, j) for j in jobs]):
            f.result()
    bad = [k for k, r in results.items() if r.get("as_expected") is False]
    if bad:
        print("UNEXPECTED VERDICTS: " + ", ".join(bad), flush=True)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
