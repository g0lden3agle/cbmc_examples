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
# Note: Purely equivalent mutants (e.g. Q15_ROUND_HALF=0, asr8 truncating toward
# zero, or perturbing a non-zero-crossing LUT entry like index 1 by 1 LSB) do
# not change the sign of g_blinky_led_out for any of the 65,536 BAM16 angles and
# are intentionally excluded so 100% kill score is achievable and meaningful.
MUTANTS = [
    ("osc_gain", "blinky.c", "#define OSC_KI_GAIN_Q15 (164)", "#define OSC_KI_GAIN_Q15 (165)",
     "Integrator gain b0 off by one"),
    ("osc_init", "blinky.c", "#define OSC_INIT_Q30 (536870912)", "#define OSC_INIT_Q30 (536870913)",
     "Integrator preload off by one LSB (Q30)"),
    ("osc_started_flag", "blinky.c", "s_osc_started = true;", "s_osc_started = false;",
     "Integrator startup latch never set"),
    ("thresh_up_const", "blinky.c", "#define OSC_THRESH_UP_Q15 ((int16_t)16384)",
     "#define OSC_THRESH_UP_Q15 ((int16_t)16383)", "Upper hysteresis threshold off by one"),
    ("thresh_up_cmp", "blinky.c", "if (integrator_out_q15 >= OSC_THRESH_UP_Q15)",
     "if (integrator_out_q15 > OSC_THRESH_UP_Q15)", "Upper threshold >= became >"),
    ("thresh_down_cmp", "blinky.c", "else if (integrator_out_q15 < OSC_THRESH_DOWN_Q15)",
     "else if (integrator_out_q15 <= OSC_THRESH_DOWN_Q15)", "Lower threshold < became <="),
    ("osc_limit_loose", "blinky.c", "#define OSC_LIMIT_Q30 (1073709056)",
     "#define OSC_LIMIT_Q30 (2147483647)", "Anti-windup rail effectively removed"),
    ("led_cmp", "blinky.c", "if (sine_wave_q15 >= 0)", "if (sine_wave_q15 > 0)",
     "LED comparator >= became >"),
    ("led_swap", "blinky.c", "g_blinky_led_out = LED_OUT_OFF_Q15;", "g_blinky_led_out = LED_OUT_ON_Q15;",
     "LED polarity swapped on sine >= 0"),
    ("led_freq", "blinky.c", "#define LED_SINE_FREQ_Q15 (262)", "#define LED_SINE_FREQ_Q15 (263)",
     "LED frequency word off by one"),
    ("led_delta_phi", "blinky.c", "#define LED_SINE_DELTA_PHI_Q15 (6554)",
     "#define LED_SINE_DELTA_PHI_Q15 (6654)", "LED delta_phi parameter perturbed (step 52 -> 53)"),
    ("asr15_floor", "blinky.c", "result = -1 - (int32_t)shifted;", "result = -(int32_t)shifted;",
     "asr15 floors toward zero instead of -infinity"),
    ("lut_zero_cross", "q15_trig.c", "1608,   804,    0,      -804,", "1608,   804,    -2,     -804,",
     "Sine LUT zero-crossing entry (idx 128) corrupted (0 -> -2)"),
    ("lut_interp", "q15_trig.c", "k_sin_lut_q15[idx + 1U]", "k_sin_lut_q15[idx]",
     "Linear interpolation disabled"),
    ("frac_mask", "q15_trig.c", "#define BAM16_FRAC_MASK (0x00FFU)", "#define BAM16_FRAC_MASK (0x007FU)",
     "Interpolation fraction loses its top bit"),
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
