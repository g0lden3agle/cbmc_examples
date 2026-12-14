#!/usr/bin/env python3
"""Mutation-test the CBMC equivalence proofs.

For every mutant in MUTANTS, copy hand-code/blinky into a scratch directory,
apply one small source edit, and re-run the CBMC proofs against the mutated
copy (HAND_BLINKY_DIR override).  A mutant is:

  KILLED    - at least one proof reports VERIFICATION FAILED (proof suite is
              sensitive to this fault: good)
  SURVIVED  - every proof still passes (either the proofs have a gap, or the
              mutant is behaviourally equivalent: review it by hand)
  ERROR     - mutant failed to build / tool error (fix the mutation)

Results are written to test/mutation/report/{results.json,mutation_report.md,
index.html}.  Pass --front-page-html when invoked as a Litani front-page-text
job so stdout contains only the HTML summary table (progress goes to stderr).
"""
import argparse
import html
import json
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent.parent
PROOFS = REPO / "test" / "cbmc" / "proofs"
HAND = REPO / "hand-code" / "blinky"
WORK = HERE / "work"
REPORT = HERE / "report"

# Cheap, high-signal proofs first so most mutants die early.  The 220-tick
# black-box proof runs last because it is the slowest.
PROOF_ORDER = [
    "blinky_02_osc_startup",
    "blinky_04_led_inductive",
    "blinky_05_master_inductive",
    "blinky_01_init",
    "blinky_06_hand_ub_strict",
    "blinky_03_osc_cycle",
]

# (id, file, old, new, description)
MUTANTS = [
    ("led_freq", "blinky.h", "#define LED_BLINK_FREQ_MILLI_HZ (UINT32_C(8000))",
     "#define LED_BLINK_FREQ_MILLI_HZ (UINT32_C(8200))", "LED blink frequency perturbed (+200 mHz)"),
    ("led_duty", "blinky.h", "#define LED_DUTY_CYCLE_PCT (50U)", "#define LED_DUTY_CYCLE_PCT (49U)",
     "LED duty cycle off by 1%"),
    ("led_cmp", "blinky.c", "if ((uint32_t)s_led_phase > LED_OFF_THRESHOLD)",
     "if ((uint32_t)s_led_phase >= LED_OFF_THRESHOLD)", "LED comparator > became >="),
    ("led_swap", "blinky.c", "g_blinky_led_out = LED_OUT_ON;", "g_blinky_led_out = LED_OUT_OFF;",
     "LED polarity broken on ON half-cycle"),
    ("led_wrap_mask", "blinky.h", "#define LED_PHASE_WRAP_MASK (UINT32_C(0xFFFF))",
     "#define LED_PHASE_WRAP_MASK (UINT32_C(0x7FFF))", "LED phase wrap mask drops MSB"),
    ("osc_gain", "blinky.h", "#define OSC_INTEGRAL_GAIN (50)", "#define OSC_INTEGRAL_GAIN (51)",
     "Oscillator integral gain off by one"),
    ("osc_thresh", "blinky.h", "#define OSC_HYST_THRESHOLD_PCT (50)", "#define OSC_HYST_THRESHOLD_PCT (51)",
     "Oscillator hysteresis threshold off by 1%"),
    ("osc_thresh_up_cmp", "blinky.c", "if (ramp_before >= OSC_THRESHOLD)", "if (ramp_before > OSC_THRESHOLD)",
     "Oscillator upper threshold >= became >"),
    ("osc_thresh_down_cmp", "blinky.c", "else if (ramp_before < -OSC_THRESHOLD)",
     "else if (ramp_before <= -OSC_THRESHOLD)", "Oscillator lower threshold < became <="),
    ("osc_ramp_sign", "blinky.c", "s_osc_ramp += OSC_STEP_GAIN * (int32_t)output;",
     "s_osc_ramp -= OSC_STEP_GAIN * (int32_t)output;", "Oscillator ramp direction inverted"),
    ("osc_init_ramp", "blinky.c", "    s_osc_ramp = OSC_THRESHOLD;", "    s_osc_ramp = 0;",
     "Oscillator init ramp cleared instead of preloaded"),
    ("osc_init_out", "blinky.c", "    s_osc_next_out = 0;", "    s_osc_next_out = OSC_OUT_LOW;",
     "Oscillator init drops 1-tick startup delay"),
]


def run_proof(mutant_dir: Path, proof: str, tag: str):
    out_dir = WORK / tag / proof
    shutil.rmtree(out_dir, ignore_errors=True)
    out_dir.mkdir(parents=True)
    cmd = [
        "make", "-C", str(PROOFS / proof), "check",
        f"HAND_BLINKY_DIR={mutant_dir}",
        f"GOTODIR={out_dir}/gotos", f"LOGDIR={out_dir}/logs",
    ]
    # Strip any inherited LITANI_* variables so nested proof builds cannot
    # interfere with an outer Litani dashboard run.
    env = {k: v for k, v in os.environ.items() if not k.startswith("LITANI")}
    t0 = time.time()
    p = subprocess.run(cmd, capture_output=True, text=True, env=env)
    text = p.stdout + p.stderr
    (out_dir / "output.txt").write_text(text)
    if "VERIFICATION SUCCESSFUL" in text:
        verdict = "pass"
    elif "VERIFICATION FAILED" in text:
        verdict = "fail"
    else:
        verdict = "error"
    return verdict, time.time() - t0


def format_front_page_table(results):
    killed = sum(r["status"] == "KILLED" for r in results)
    colors = {"KILLED": "#c8f7c5", "SURVIVED": "#f7c5c5", "ERROR": "#f7e9c5"}
    lines = [
        "<table>",
        f'<tr><td colspan="4" style="font-weight: bold">'
        f'Mutation Tests ({killed}/{len(results)} killed)</td></tr>',
        '<tr><th style="text-align:left;padding-right:1em">Mutant</th>'
        '<th style="text-align:left;padding-right:1em">Description</th>'
        '<th style="text-align:left;padding-right:1em">Result</th>'
        '<th style="text-align:left">Killed by</th></tr>',
    ]
    for r in results:
        lines.append(
            f'<tr style="background:{colors[r["status"]]}">'
            f'<td style="padding-right:1em"><code>{html.escape(r["id"])}</code></td>'
            f'<td style="padding-right:1em">{html.escape(r["description"])}</td>'
            f'<td style="padding-right:1em"><b>{r["status"]}</b></td>'
            f'<td>{html.escape(r.get("killed_by") or "-")}</td></tr>'
        )
    lines.append("</table>")
    return "\n".join(lines)


def write_reports(results):
    (REPORT / "results.json").write_text(json.dumps(results, indent=2))
    killed = sum(r["status"] == "KILLED" for r in results)
    lines = ["# Mutation test report", "",
             f"**Mutation score: {killed}/{len(results)} killed**", "",
             "| Mutant | File | Description | Result | Killed by |", "|---|---|---|---|---|"]
    for r in results:
        lines.append(f"| {r['id']} | {r['file']} | {r['description']} | {r['status']} | {r.get('killed_by') or '-'} |")
    (REPORT / "mutation_report.md").write_text("\n".join(lines) + "\n")
    colors = {"KILLED": "#c8f7c5", "SURVIVED": "#f7c5c5", "ERROR": "#f7e9c5"}
    rows = "".join(
        f"<tr style='background:{colors[r['status']]}'><td>{html.escape(r['id'])}</td>"
        f"<td>{html.escape(r['file'])}</td><td>{html.escape(r['description'])}</td>"
        f"<td>{r['status']}</td><td>{html.escape(r.get('killed_by') or '-')}</td>"
        f"<td>{', '.join(f'{p}={v['verdict']}' for p, v in r['proofs'].items())}</td></tr>"
        for r in results)
    (REPORT / "index.html").write_text(
        "<html><body><h1>Mutation test report</h1>"
        f"<p>Mutation score: <b>{killed}/{len(results)}</b> killed</p>"
        "<table border=1 cellpadding=4><tr><th>Mutant</th><th>File</th><th>Description</th>"
        f"<th>Result</th><th>Killed by</th><th>Proofs run</th></tr>{rows}</table></body></html>")


def main():
    parser = argparse.ArgumentParser(description="Run CBMC mutation tests on hand-code/blinky.")
    parser.add_argument("--front-page-html", action="store_true",
                        help="Emit an HTML summary table to stdout for Litani front-page-text.")
    parser.add_argument("mutants", nargs="*", help="Optional subset of mutant IDs to run.")
    args = parser.parse_args()

    log_stream = sys.stderr if args.front_page_html else sys.stdout
    only = set(args.mutants)
    shutil.rmtree(WORK, ignore_errors=True)
    REPORT.mkdir(exist_ok=True)
    results = []
    for mid, fname, old, new, desc in MUTANTS:
        if only and mid not in only:
            continue
        mdir = WORK / mid / "src"
        shutil.copytree(HAND, mdir, ignore=shutil.ignore_patterns("build"))
        src = (mdir / fname).read_text()
        if src.count(old) != 1:
            results.append(dict(id=mid, file=fname, description=desc, status="ERROR",
                                note=f"pattern matched {src.count(old)} times", proofs={}))
            print(f"[{mid}] ERROR pattern matched {src.count(old)} times", file=log_stream, flush=True)
            continue
        (mdir / fname).write_text(src.replace(old, new))
        proofs = {}
        status = "SURVIVED"
        for proof in PROOF_ORDER:
            verdict, secs = run_proof(mdir, proof, mid)
            proofs[proof] = dict(verdict=verdict, seconds=round(secs, 1))
            print(f"[{mid}] {proof}: {verdict} ({secs:.0f}s)", file=log_stream, flush=True)
            if verdict == "fail":
                status = "KILLED"
                break
            if verdict == "error":
                status = "ERROR"
                break
        results.append(dict(id=mid, file=fname, description=desc, status=status,
                            killed_by=next((p for p, v in proofs.items() if v["verdict"] == "fail"), None),
                            proofs=proofs))
    write_reports(results)
    survivors = [r for r in results if r["status"] != "KILLED"]
    if args.front_page_html:
        print(format_front_page_table(results))
    else:
        print(f"\n{len(results) - len(survivors)}/{len(results)} mutants killed; report: {REPORT}/index.html")
    return 1 if survivors else 0


if __name__ == "__main__":
    sys.exit(main())
