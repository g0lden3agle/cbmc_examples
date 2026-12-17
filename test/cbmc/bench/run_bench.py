#!/usr/bin/env python3
"""A/B/C(/D) solver benchmark for the UAV equivalence proofs.

Runs every selected proof (test/cbmc/proofs/uav_*) under every selected solver
configuration, with a wall-clock timeout, and records the verdict, wall time,
CBMC's own phase timings (symex / solver), peak RSS, the SAT backend CBMC
reports, and the --refine-dyadic statistics line.

Results accumulate in a JSON file keyed by (proof, config): running again with
other configs (e.g. the CaDiCaL ones, after build_cadical.sh) adds to the same
data, and --skip-existing resumes an interrupted run. The Markdown table is
regenerated from the whole JSON file after every run.

The goto binaries come from the proofs' own `make goto` (system goto-cc, as
litani builds them); cbmc reads them unchanged. The cbmc arguments are the
proof's own (`make print-cbmc-args`, i.e. exactly what `make check` / litani
uses) plus the configuration's flags plus `--verbosity 8` for the timings.

Usage (from anywhere):
  test/cbmc/bench/run_bench.py --list-configs
  test/cbmc/bench/run_bench.py -c A0,B,C,D -t 900 -j 2
  test/cbmc/bench/run_bench.py -c B-cad,C-cad,D-cad -p 'uav_1*' --skip-existing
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

HERE = Path(__file__).resolve().parent
PROOFS = HERE.parent / "proofs"
HOME = Path.home()


def binary(env, default):
    return os.environ.get(env, str(default))


# name -> (binary, extra flags, description)
def configs():
    system = binary("CBMC_SYSTEM", "/usr/bin/cbmc")
    fork = binary("CBMC_FORK", HOME / "cbmc/build/bin/cbmc")
    patched = binary("CBMC_PATCHED", HOME / "cbmc-lazy-congruence/build/bin/cbmc")
    up_cad = binary("CBMC_UPSTREAM_CADICAL", HOME / "cbmc-bench/upstream/bench-cadical/build/bin/cbmc")
    fork_cad = binary("CBMC_FORK_CADICAL", HOME / "cbmc/bench-cadical/build/bin/cbmc")
    patched_cad = binary("CBMC_PATCHED_CADICAL", HOME / "cbmc-lazy-congruence/bench-cadical/build/bin/cbmc")
    dy = ["--refine-dyadic"]
    cad = ["--sat-solver", "cadical"]
    table = {
        # MiniSat 2.2.1 (the default SAT backend of both builds and of the distro cbmc)
        "A0": (system, [], "cbmc 6.6.0 (distro), eager bit-blasting"),
        "A": (fork, [], "fork, eager bit-blasting (upstream code path)"),
        "R": (fork, ["--refine-arithmetic"], "fork, classic CBMC arithmetic refinement"),
        "B": (fork, dy, "fork, --refine-dyadic (all optimisations)"),
        "C1": (fork, dy + ["--no-dyadic-congruence"], "fork, --refine-dyadic without congruence sharing"),
        "C2": (fork, dy + ["--no-dyadic-linear"], "fork, --refine-dyadic without linear (M=2) bounds"),
        "C": (fork, dy + ["--no-dyadic-congruence", "--no-dyadic-linear"],
              "fork, --refine-dyadic, both optimisations off"),
        "D": (patched, dy, "fork + lazy congruence patch, --refine-dyadic"),
        "D0": (patched, dy + ["--no-dyadic-lazy-congruence"], "patched build with the patch switched off (= B)"),
    }
    # CaDiCaL: same configurations on the builds made by build_cadical.sh
    # (sat_impl="minisat2;cadical"; --sat-solver cadical selects CaDiCaL).
    table.update({
        "Au": (up_cad, [], "cbmc 6.11.0 release, eager, MiniSat"),
        "A-cad": (up_cad, cad, "cbmc 6.11.0 release, eager, CaDiCaL"),
        "Af-cad": (fork_cad, cad, "fork, eager, CaDiCaL"),
        "R-cad": (fork_cad, ["--refine-arithmetic"] + cad, "fork, classic refinement, CaDiCaL"),
        "B-cad": (fork_cad, dy + cad, "fork, --refine-dyadic, CaDiCaL"),
        "C1-cad": (fork_cad, dy + ["--no-dyadic-congruence"] + cad, "fork, dyadic, no congruence, CaDiCaL"),
        "C2-cad": (fork_cad, dy + ["--no-dyadic-linear"] + cad, "fork, dyadic, no linear bounds, CaDiCaL"),
        "C-cad": (fork_cad, dy + ["--no-dyadic-congruence", "--no-dyadic-linear"] + cad,
                  "fork, dyadic, both optimisations off, CaDiCaL"),
        "D-cad": (patched_cad, dy + cad, "fork + lazy congruence patch, dyadic, CaDiCaL"),
    })
    return table


def make_var(proof_dir, target):
    out = subprocess.run(["make", "-s", "-C", str(proof_dir), target], capture_output=True, text=True, check=True)
    return out.stdout.strip()


RUNTIME_RE = re.compile(r"^Runtime ([A-Za-z -]+): ([0-9.]+)s", re.M)
SOLVER_RE = re.compile(r"(?:Running propositional reduction|Passing problem to|Running refinement loop with|"
                       r"Solving with) ?(?:refinement loop with |propositional reduction)?(.*)$", re.M)
FAILED_RE = re.compile(r"^\*\* ([0-9]+) of ([0-9]+) failed", re.M)


def parse_log(text):
    info = {}
    if "VERIFICATION SUCCESSFUL" in text:
        info["verdict"] = "SUCCESS"
    elif "VERIFICATION FAILED" in text:
        info["verdict"] = "FAILED"
    m = FAILED_RE.search(text)
    if m:
        info["failed"], info["properties"] = int(m.group(1)), int(m.group(2))
    runtimes = {}
    for name, secs in RUNTIME_RE.findall(text):
        key = name.strip().lower().replace(" ", "_").replace("-", "_")
        runtimes[key] = runtimes.get(key, 0.0) + float(secs)
    if runtimes:
        info["runtime"] = runtimes
    for line in text.splitlines():
        if "MiniSAT" in line or "CaDiCaL" in line or "Glucose" in line:
            info["sat_backend"] = "CaDiCaL" if "CaDiCaL" in line else ("MiniSat" if "MiniSAT" in line else "Glucose")
            break
    dy = [ln for ln in text.splitlines() if "dyadic" in ln.lower() and ("stat" in ln.lower() or "congruence_hits" in ln)]
    if dy:
        info["dyadic_stats"] = dy[-1].strip()
    m = re.search(r"Total iterations: ([0-9]+)", text) or re.search(r"BV-Refinement: iteration ([0-9]+)(?!.*iteration)",
                                                                       text, re.S)
    if m:
        info["refinement_iterations"] = int(m.group(1))
    return info


def run_one(proof, cfg_name, cfg, timeout, logdir, mem_mb):
    exe, flags, _ = cfg
    proof_dir = PROOFS / proof
    args = make_var(proof_dir, "print-cbmc-args").split()
    goto = make_var(proof_dir, "print-harness-goto")
    cmd = ["/usr/bin/time", "-f", "BENCH_TIME %e %M", exe] + args + flags + ["--verbosity", "8", goto]
    log = logdir / proof / f"{cfg_name}.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    t0 = time.monotonic()
    with open(log, "w") as fh:
        fh.write("# " + " ".join(cmd) + "\n")
        fh.flush()
        def limit():
            os.setsid()  # own process group, so a timeout can kill cbmc and not just /usr/bin/time
            if mem_mb:
                resource.setrlimit(resource.RLIMIT_AS, (mem_mb << 20, mem_mb << 20))
        proc = subprocess.Popen(cmd, stdout=fh, stderr=subprocess.STDOUT, preexec_fn=limit)
        try:
            rc = proc.wait(timeout=timeout)
            timed_out = False
        except subprocess.TimeoutExpired:
            os.killpg(proc.pid, signal.SIGKILL)
            proc.wait()
            rc = None
            timed_out = True
    wall = time.monotonic() - t0
    text = log.read_text(errors="replace")
    rec = {"proof": proof, "config": cfg_name, "binary": exe, "flags": flags, "timeout_s": timeout,
           "wall_s": round(wall, 2), "rc": rc, "mem_limit_mb": mem_mb, "date": time.strftime("%Y-%m-%d %H:%M:%S"), "log": str(log)}
    rec.update(parse_log(text))
    m = re.search(r"BENCH_TIME ([0-9.]+) ([0-9]+)", text)
    if m:
        rec["max_rss_mb"] = round(int(m.group(2)) / 1024, 1)
    if timed_out:
        rec["verdict"] = "TIMEOUT"
    elif "verdict" not in rec:
        oom = ("bad_alloc" in text or "Out of memory" in text or "out of memory" in text
               or "memory exhausted" in text)
        # SIGKILL that is not our timeout: the kernel OOM killer (machine out of
        # memory with -j runs in parallel), not this run's own RLIMIT_AS
        if "terminated by signal 9" in text:
            oom = True
            rec["killed_by_system_oom"] = True
        rec["verdict"] = "OOM" if oom else "ERROR"
    return rec


def fmt_cell(r):
    if r is None:
        return ""
    v = r["verdict"]
    if v == "TIMEOUT":
        return f"TO ({int(r['timeout_s'])}s)"
    if v == "OOM":
        if r.get("killed_by_system_oom"):
            return f"OOM (system, {r.get('max_rss_mb', 0):.0f} MB)"
        return f"OOM ({r.get('mem_limit_mb')} MB)"
    rt = r.get("runtime", {})
    solver = rt.get("solver") or rt.get("decision_procedure")
    s = f"{'✓' if v == 'SUCCESS' else v} {r['wall_s']:.0f}s"
    if solver is not None:
        s += f" (sat {solver:.0f}s)"
    return s


def write_markdown(results, path, cfg_table):
    proofs = sorted({r["proof"] for r in results.values()})
    order = list(cfg_table.keys())
    cfgs = [c for c in order if any(r["config"] == c for r in results.values())]
    lines = ["# UAV equivalence proofs: solver benchmark", "",
             "Generated by test/cbmc/bench/run_bench.py from results.json. A cell is the verdict and wall time "
             "(symex + solver), with CBMC's own solver time in parentheses; TO = timed out, OOM = hit the per-run memory limit.", "",
             "| proof | " + " | ".join(cfgs) + " |", "|---|" + "---|" * len(cfgs)]
    for p in proofs:
        lines.append(f"| {p} | " + " | ".join(fmt_cell(results.get(f"{p}|{c}")) for c in cfgs) + " |")
    lines += ["", "| config | binary | flags | description |", "|---|---|---|---|"]
    for c in cfgs:
        exe, flags, desc = cfg_table[c]
        lines.append(f"| {c} | `{exe}` | `{' '.join(flags)}` | {desc} |")
    path.write_text("\n".join(lines) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-c", "--configs", default="A0,A,B,C1,C2,C,D", help="comma-separated config names")
    ap.add_argument("-p", "--proofs", default="uav_*", help="glob over test/cbmc/proofs (comma-separated)")
    ap.add_argument("-t", "--timeout", type=float, default=900, help="wall-clock timeout per run [s]")
    ap.add_argument("-j", "--jobs", type=int, default=2, help="runs in parallel (mind RAM)")
    ap.add_argument("-m", "--mem-limit-mb", type=int, default=2200, help="address-space limit per run (0: none)")
    ap.add_argument("-o", "--out", default=str(HERE / "results.json"))
    ap.add_argument("--markdown", default=str(HERE / "results.md"))
    ap.add_argument("--logdir", default=str(HERE / "logs"))
    ap.add_argument("--skip-existing", action="store_true", help="skip (proof, config) pairs already in --out")
    ap.add_argument("--no-goto", action="store_true", help="do not run `make goto` first")
    ap.add_argument("--list-configs", action="store_true")
    a = ap.parse_args()

    table = configs()
    if a.list_configs:
        for k, (exe, flags, desc) in table.items():
            ok = "ok " if Path(exe).exists() else "-- "
            print(f"{ok}{k:7s} {desc}\n        {exe} {' '.join(flags)}")
        return 0

    names = [c.strip() for c in a.configs.split(",") if c.strip()]
    for c in names:
        if c not in table:
            sys.exit(f"unknown config {c}; see --list-configs")
        if not Path(table[c][0]).exists():
            sys.exit(f"config {c}: binary {table[c][0]} not found (build it, or set its CBMC_* variable)")
    globs = [g.strip() for g in a.proofs.split(",")]
    proofs = sorted(d.name for d in PROOFS.iterdir()
                    if (d / "cbmc-proof.txt").exists() and any(fnmatch.fnmatch(d.name, g) for g in globs))

    out = Path(a.out)
    results = json.loads(out.read_text()) if out.exists() else {}
    lock = threading.Lock()

    if not a.no_goto:
        for p in proofs:
            subprocess.run(["make", "-s", "-C", str(PROOFS / p), "goto"], check=True,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    jobs = [(p, c) for p in proofs for c in names
            if not (a.skip_existing and f"{p}|{c}" in results)]
    print(f"{len(jobs)} runs: {len(proofs)} proofs x {len(names)} configs, timeout {a.timeout:.0f}s, -j{a.jobs}",
          flush=True)

    def task(pc):
        p, c = pc
        rec = run_one(p, c, table[c], a.timeout, Path(a.logdir), a.mem_limit_mb)
        with lock:
            results[f"{p}|{c}"] = rec
            out.write_text(json.dumps(results, indent=1, sort_keys=True))
            write_markdown(results, Path(a.markdown), table)
            print(f"{p:28s} {c:7s} {fmt_cell(rec)}", flush=True)

    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(task, jobs))
    return 0


if __name__ == "__main__":
    sys.exit(main())
