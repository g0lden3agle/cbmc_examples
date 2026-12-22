# `doc/paper-02/` — Paper 2 Planning Notes (Deferred)

**Status:** Idea / design stub only. Keep deferred until Paper 1 ([../paper/README.md](../paper/README.md), [../paper/main.pdf](../paper/main.pdf)) and `paper-v1-controls` are finalized.

**Working Title:** *Steering LLM Refactoring of Embedded Controllers with Empirically Grounded CBMC Skills*

---

## 1. Purpose

Paper 1 establishes the empirical CBMC methodology (basis selection, congruence trade-offs, two-sided compositional cuts, `X5` trace-mining triage, and regime-specific flags across **Blinky**, **FOC**, and **UAV**) and packages its decision matrix as a practical playbook.

Paper 2 evaluates whether packaging those findings into a machine-readable agent skill (`SKILL.md`) actually improves general-purpose LLM agents when asked to:
1. Refactor X2C-generated embedded C (`mbd/<family>/`) into clean, readable hand-written C (e.g., BARR-C:2018 style), and
2. Construct sound, bit-precise CBMC equivalence proofs under the same specification and rules.

Separating this into Paper 2 keeps Paper 1 a tight formal-verification case study, while giving the LLM-agent evaluation the full experimental rigor its reviewers expect (multiple models, repeats, prompt/contamination audits, and independent grading).

---

## 2. Refined Hypothesis (What the Skill Should Actually Change)

Paper 1 already showed that **uncut full-step monoliths** (`uav_20`, `foc_10`, `foc_10b`) defeat every solver even with optimal flags, so a `SKILL.md` should *not* be expected to eliminate compositional splitting altogether. Instead, the testable hypotheses are:

- **More comprehensive *arithmetic* proofs:** Agents given the skill prove real-arithmetic `FOC` cones (and `foc_11`) directly without falling back to hand-written UF stubs, and close harder `float32` step cones (`ekf`, `gps`, `lateral`, `longitudinal`) that stall under stock CBMC or crosswise-enabled classic refinement.
- **Better proof discipline and fewer dead ends:** Skill-guided agents place sound two-sided cuts early instead of burning budget on uncut monoliths, triage stalls via `X5`-style native trace mining rather than guessing flags, and produce fewer vacuous or under-constrained proofs.

---

## 3. Experimental Design & Guardrails

### Arms
- **Control (Arm A):** General-purpose agent with `cand/upstream-superset` (`47639f8d83`), **no** `SKILL.md`.
- **Treatment (Arm B):** Same model, prompt, budget, and `cand/upstream-superset` (`47639f8d83`) binary, **with** `SKILL.md`.
- **Optional Baseline (Arm C):** Same agent with **stock CBMC 6.11.0** (no `SKILL.md`), separating tool improvements from skill guidance.

### Sandbox Isolation (Critical)
Each trial runs in a clean workspace containing **only**:
- `mbd/<family>/` (the X2C-generated C reference and specification),
- compiler and pinned `cbmc` binary,
- (Arm B only) `SKILL.md` and any standalone triage script it references.

Never expose `hand-code/`, `test/cbmc/proofs/`, `test/mutation/`, `doc/`, or repo history, so agents cannot peek at existing proofs or cuts.

### Independent Automated Grader (Non-Vacuity)
Agents under budget pressure frequently "prove" equivalence by adding overly strong `__CPROVER_assume(...)`, weakening assertions, or stubbing out hard arithmetic. Every submitted `(hand_code, proofs)` artifact should be graded independently for:
1. **Equivalence proof completeness:** number of required output/state obligations proved, and **real-arithmetic vs. UF-stubbed** coverage.
2. **Cut soundness:** every compositional cut is two-sided, with both lemma and consumer sides proved.
3. **Assumption audit:** assumptions match the documented input/state contract (no silent domain restriction).
4. **Seeded-mutant rejection:** known behavioral mutants injected into the agent's hand C (or reference) must `FAIL` under the agent's proof commands.
5. **Native differential fuzzing:** e.g., $10^6$ random input steps (including IEEE-754 and `INT32_MIN` edge cases) comparing the agent's hand C against `mbd/<family>/`.
6. **Code quality / style checks:** compiler warnings, optional BARR-C / `clang-format` / UB checks (`--signed-overflow-check`, `--nan-check`, etc.).

### Repeats, Models, & Metrics
- **Benchmarks:** Blinky (sanity/control), FOC (Q31), UAV (Float32 + EKF).
- **Repeats:** $n \ge 3\text{–}5$ trials per `(family, arm, model)` under identical wall-clock and token budgets.
- **Models:** At least 2 distinct general-purpose model families to avoid single-model conclusions.
- **Metrics:** Verified obligation coverage (total and real-arithmetic), mutant-kill rate, fuzz-pass rate, vacuous-proof rate, wall-clock time, token/cost usage, and number of dead-end solver invocations / timeouts.

---

## 4. Tentative Section Outline

1. **Introduction** — Why LLM-assisted MBD-to-hand-C refactoring fails at formal verification out of the box; summary of Paper 1's empirical foundation and Paper 2's A/B evaluation.
2. **The Verification Skill (`SKILL.md`)** — Design and structure distilled from Paper 1's decision matrix (compositional cuts, `X5` triage, Float32 vs. Q31 flag selection, mutant checks).
3. **Experimental Protocol & Grading Harness** — Sandbox isolation, arms (A/B/optional C), model selection, budgets, and the automated non-vacuity/mutant/fuzzing grader.
4. **Results** — Proof coverage (real-arith vs. UF), mutant rejection, vacuity rates, wall-clock/token efficiency, and cross-model consistency across Blinky, FOC, and UAV.
5. **Failure Mode Analysis** — Categorized failure modes of unguided vs. guided agents (over-assuming, uncut monolith thrashing, crosswise EKF trap, `INT32_MIN`/rounding pitfalls).
6. **Threats to Validity** — Prompt sensitivity, benchmark reuse / potential contamination, model version drift, and X2C-specific generalizability.
7. **Related Work & Conclusion** — Positioning against LLM-for-verification / autoformalization / proof-repair literature, and takeaways for agent-friendly verification tooling.

---

## 5. Open Questions to Resolve Before Starting
- Finalize `SKILL.md` after Paper 1's `paper-v1-controls` results land (especially `S2-refine-cad` on `47639f8d83`).
- Decide whether to include a **held-out fourth embedded controller** (not in Paper 1) to test out-of-distribution generalization.
- Pick target model families, per-trial budgets, and venue.
