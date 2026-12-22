# Critique notes on the paper README (2026-12-22)

These notes review [README.md](README.md) as it stood on 2026-12-22, against `runs/paper-v1` (Ryzen 7 5800X), the results notes under `test/cbmc/bench/experiments/results/` and the experiment log. The outline, the four findings and the decision-matrix framing are sound. The items below are claims that go beyond the evidence or cannot be traced to it, and gaps a reviewer would ask about. Item numbers are used by the control suite `paper-v1-controls` (`test/cbmc/bench/suites.json`), which is meant to settle the ones marked **[control]**.

## Claims to fix or source

1. **Finding 2.2: "Bitwuzla and eager sharing time out at 3600 s" on Park, inverse Park and vlim.** This holds for inverse Park and vlim, but not for Park: S-eager-cad proves Park in 2406 s (`runs/paper-v1`, 3600 s part). The "1–3 s" figure is for the dyadic configurations. Classic Rucci-cad needs 9–12 s on vlim.

2. **Finding 2.2: credits "MSB-first dyadic intervals" for filters, Clarke and qloop.** This attribution is confounded. **[control: part 2]**
   - S-dyadic-cad also has crosswise lazy congruence and CaDiCaL.
   - The same dyadic code with MiniSat (S-dyadic, XD-comm) fails all three.
   - Classic refinement with crosswise and CaDiCaL proves Clarke (Rucci-cad 1754 s, S-refine-cad 1298 s) and qloop (199 s, 71 s). Only filters is proved by the dyadic configurations alone.
   - Safer wording: "the dyadic + crosswise + CaDiCaL combination". The control runs S-dyadic-cad without crosswise (`--no-dyadic-lazy-commutative`) on the 6 hard cones.

3. **Finding 1: the crosswise-cost mechanism.**
   - "Accidental value coincidences in spurious models widen collisions" is plausible, but the text states it as measured fact. Either measure it, for example by counting lemmas that never become active in the final proof, or call it a hypothesis.
   - The figures "68 → 71 full-multiplier fallbacks, +79k clauses" are in no results file I could find. They need a results folder, or they should be removed.
   - The NaN-tolerant EKF flip (D-cad ✓ 1956 s, results/nan-tolerant-ekf, against TO at 3600 s on the Ryzen) compares different binaries on different machines. **[control: part 3]** S-dyadic-cad without crosswise on the NaN-tolerant EKF.

4. **Finding 4: "uncut monoliths defeat every CBMC configuration and external SMT solver at 3600 s / 8 GB".** The paper-v1 run tried `uav_20`, `foc_10` and `foc_10b` at 900 s and 2000 MB. No SMT solver was run on `foc_10` or `foc_10b`. State the budgets actually used, or run them at 3600 s / 8 GB.

5. **Finding 4: "exposing 6 upstream bugs".** This reads as if the superset validation found them. It found one (issue 06); the others came from the study over time (X6 → issue 01, L1 → issue 04, and so on). Say "the study found six".

6. **Decision matrix row 2a (classic refinement for Float32).** The EKF evidence comes from the prototype (`f34cf82a77`), with gap flags + int-point (✓ 181 s locally) and Ruc-gap-cad (✓ 119 s on the Ryzen). Those exact flags have not been run on the post-split superset `47639f8d83` that the row recommends. **[control: part 1]** S2-refine-cad on the 10 hard UAV proofs; S2-refine-comm-cad should then reproduce S-refine-cad's EKF timeout.

7. **Numbers I could not trace.**
   - **X6 "~7–9 min/mode".** The unit test's own estimate on the 2-core machine was 12–14 min single-threaded. Say which machine and how many threads.
   - **The dyadic speedups (1.4–11.1×) and `foc_11` real arithmetic at 73 MB RSS.** Confirm each against its results file before it goes in a table.
   - **"10/10 across flag subsets" (Finding 2.1).** This is a union over configurations, and it mixes a 2-core-only cell (`m24+tt` longitudinal, 76 s) with Ryzen cells. Say both.

## Gaps in the outline

- **Related work and positioning.** Section 02 is background only. Reviewers will expect comparison with:
  - CEGAR with uninterpreted-function abstraction (Andraus & Sakallah);
  - the bit-vector abstraction behind `bv_refinement` (Bryant et al.);
  - Bitwuzla's abstraction module (CAV 2024);
  - ACDCL for floating point (Brain et al.).

  The honest framing is an engineering and industrial case-study contribution, not new decision-procedure theory, and the introduction should say so.

- **Threats to validity.**
  - Most cells are single runs, and SAT-solver luck flips cells. Example: Ruc-gap with MiniSat proved GPS on the Ryzen (550 s) but nothing on the 2-core machine.
  - There are only two machines.
  - MiniSat and CaDiCaL disagree sharply on EKF.

  Report repeats for the headline cells, at least the 6 hard FOC cones under S-dyadic-cad and EKF under S-dyadic.

- **Venue list.**
  - LMCS is a logic journal, and an empirical tool study fits it poorly. STTT first, then FMSD or SCP, is the better order.
  - The NFM deadline and the cost figures in the table should be checked against the venues' current calls before you rely on them.

- **Which superset the numbers come from.** The README cites the post-freeze commit `47639f8d83`, but every `runs/paper-v1` number for S-refine comes from the frozen `paper-v1/upstream-superset` (`cec8aa5998`), where crosswise is always on inside `--refine-congruence`. That is why S-refine-cad times out on EKF there. The paper should state which build each table uses.

## Resolved by `paper-v1-controls` (Ryzen, 2026-12-22)

- **Item 2 (attribution on filters, Clarke, qloop): resolved.** Dyadic without commutative matching proves filters (262 s) and Clarke (317 s), so the dyadic enclosures win those two. qloop, inverse Park and vlim need commutative matching: without it, neither dyadic nor tuned refinement proves them in 3600 s. Park needs neither (2 s everywhere); its earlier Rucc-cad timeout was missing int-point, not missing matching.
- **Item 3 (crosswise cost): extended.** The cost also hits dyadic refinement: on NaN-tolerant EKF, dyadic without commutative matching proves it in 1089 s, while every configuration with matching times out at 3600 s. The mechanism is still a hypothesis.
- **Item 6 (decision-matrix row 2a): confirmed with CaDiCaL only.** Tuned refinement on `47639f8d83` proves 9/10 hard UAV with CaDiCaL (EKF 115 s); adding `--refine-congruence-comm` loses EKF again. With MiniSat it proves 8/10 (no EKF).
- The second draft (story-order rewrite) incorporates all three.
