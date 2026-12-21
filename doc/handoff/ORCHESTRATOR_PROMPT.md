# Orchestrator Prompt: Final Loose Ends, Workspace Consolidation, & Pre-Ryzen Tag Prep

You are the orchestrator agent closing out the final solver loose ends, consolidating scattered workspaces into `~/cbmc_examples`, wiring `reproduce.py` / `build_variants.sh` for one comprehensive Ryzen 7 5800X run, and preparing frozen git branches/tags for Scott's sign-off.

Work autonomously through [LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md](LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md) in order (Tasks 1 $\to$ 6). Delegate well-scoped coding, unit-testing, and file-consolidation subtasks to cheaper worker subagents with exact file paths, line numbers, and acceptance checks, while managing builds and benchmark queues yourself so machine limits are never exceeded.

---

## Read First (In This Order)
1. `~/cbmc_examples/doc/handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md` — **your step-by-step execution specification.**
2. `~/cbmc_examples/test/cbmc/bench/build_variants.sh`, `reproduce.py`, `run_bench.py`, and `suites.json` — how multi-machine builds and benchmark suites work.
3. `~/change-of-bases-theory/README.md` and `~/change-of-bases-theory/cbmc-experiment-log.md` — conventions from `X0–X7` + `X1b`.
4. `~/cbmc-dyadic-upstream/README.md` and `~/cbmc-dyadic-upstream/results/ryzen-5800x/README.md` — the `refine-congruence` prototype setup and the first Ryzen 7 5800X analysis.

---

## Hard Rules & Machine Guardrails
- **Local Machine Budget (2 physical cores, 7.7 GiB RAM, shared desktop):**
  - At most **2** `cbmc` or SMT solver processes running at once (`-j2`), **2000 MB** address-space limit (`run_bench.py -m 2000`).
  - Never run `ninja` while 2 benchmark runs are active. Build with `nice -n 19 ninja -j2`.
  - Always use `ccache` (`CCACHE_BASEDIR=$HOME`) and set `TMPDIR=$HOME/cbmc-bench/tmp-exp` (on disk, **never** `/tmp` RAM tmpfs).
- **Code & Guardrail Discipline in CBMC Worktrees:**
  - **On the historical/ablation branches (`Tasks 1–3`):** Do **not** edit `src/solvers/floatbv/float_utils.*`, `src/solvers/floatbv/float_bv.*`, `src/ansi-c/library/math.c`, or `src/util/ieee_float.*`. Keep every new behavioral flag **off by default** so existing benchmark configurations (`B`, `D`, `XD`, `Ruc`, `Ruc-cad`, `Ax-cad`, `Bzb`) remain bit-for-bit CNF-invariant.
  - **On the new `cand/upstream-superset` branch (`Task 4`, branched from `develop` tip `a48c7a531c`):** This branch *is* the clean, self-contained superset of every upstream bugfix and feature PR we plan to submit (and **excludes** negative/neutral research experiments like `--polynorm`, `--polynorm-shifts`, `--dyadic-lsb-cells`, `--dyadic-class-lemmas`). On `cand/upstream-superset` *only*, apply the real upstream fixes directly in their proper upstream files (`float_utils.cpp`, `float_bv.cpp`, `ieee_float.cpp`, `run.cpp`, `smt2_conv.cpp`, `boolbv.cpp`, `refine_arithmetic.cpp`, `dyadic_interval.*`, `lower_dyadic_math.*`), organized as a clean commit-per-PR stack (`A1..A5` $\to$ `B1..B2` $\to$ `C1` $\to$ `D1..D3`).
  - Run `clang-format -i` on all touched C++ files.
- **Soundness First:**
  - Every new or ported solver feature must pass its unit test, pass `regression/cbmc/dyadic_refinement` (or `Float*` smoke tests), and make its **mutant controls FAIL** before you trust any `SUCCESS` timing.
- **Git & Remote Safety (CRITICAL):**
  - Do **not** delete `~/change-of-bases-theory` or `~/cbmc-dyadic-upstream` after copying their contents into `~/cbmc_examples` (leave the originals intact as read-only backups until Scott removes them).
  - Never open upstream issues/PRs or touch `diffblue/cbmc`.
  - Prepare all final local branches and annotated tag commands in **Task 6**, verify `reproduce.py check` locally, and **STOP to ask Scott for explicit approval before running `git push` to `origin` (`meowFlute/cbmc` and `meowFlute/cbmc_examples`)**—unless Scott explicitly pre-authorized pushing when launching you.

---

## Delegation Pattern (Saving Credits)
- Use cheaper worker subagents (`flash` / `low` / standard coding worker) for:
  1. Implementing `ieee_float_eval_div` + unit test in Task 1 (root cause and algorithm are already specified in the plan).
  2. Implementing `--refine-congruence-comm`, `--refine-int-point`, `--refine-trivial-bypass`, and `--refine-topo-taint` in Tasks 2–3 (exact files and lines are given in the plan).
  3. Assembling and running unit/CORE regression checks on the clean `cand/upstream-superset` stack in Task 4 (exact commit sequence `A1..A5`, `B1..B2`, `C1`, `D1..D3` and patch locations are given in the plan).
  4. Copying/merging markdown and results directories in Task 5 and verifying zero broken relative links.
- Keep benchmark scheduling (`run_bench.py -j2`) and git branch stacking/rebasing under your own control so two subagents never edit the same git tree simultaneously.

---

## Done Means
1. **Task 1 (`Float-div-subnormal`):** `regression/cbmc/Float-div-subnormal` passes `9/9` under `--refine-dyadic`; `unit "[dyadic]"` and `dyadic_refinement` `36/36` pass; `uav_04`/`uav_10` invariance holds; upstream bug note saved in `doc/upstream-drafts/issue-04-ieee-float-div-subnormal/`.
2. **Task 2 (`X1b` on PR2 prototype):** `--refine-congruence-comm` (and `--refine-int-point`) implemented, mutant-checked, and measured on the 6 hard real-arithmetic FOC cones + UAV smoke (`results/refine-congruence-comm/README.md`).
3. **Task 3 (`7/10` $\to$ `9/10` UAV gap ablation):** `--max-node-refinement 24`, `--refine-trivial-bypass`, and `--refine-topo-taint` measured on `uav_13_step_ekf`, `uav_14_step_gps`, and `uav_16_step_longitudinal` (`results/refine-gap-ablation/README.md`).
4. **Task 4 (`cand/upstream-superset` branch & full local test pass):** Clean commit-per-PR stack built on upstream `develop` (`a48c7a531c`), verified locally against CBMC's full `unit` suite, CBMC's ~1,007-test `regression/cbmc` CORE suite + `Float*`/arithmetic differential checks across `S-eager`, `S-refine`, and `S-dyadic`, and `cbmc_examples` UAV/FOC mutants + smoke proofs (`results/upstream-superset/README.md`).
5. **Task 5 (Consolidation):** `results/ryzen-5800x`, `exp/basis-theory`, `~/change-of-bases-theory`, and `~/cbmc-dyadic-upstream` cleanly consolidated into `~/cbmc_examples` (no `.csv.gz` or `logs/` tracked, newer Dec 20 18:34 README updates preserved).
6. **Task 6 (Frozen Branches, `build_variants.sh` / `suites.json`, & Tag Readiness):** All 6 frozen branches (`dyadic-mra`, `dyadic-lazy-congruence`, `basis-experiments`, `refine-congruence`, `smt2-fpa-struct`, and **`upstream-superset`**) ready in `meowFlute/cbmc`, `build_variants.sh` + `reproduce.py` + `suites.json` updated with `exp`/`exp-cad` and `superset`/`superset-cad` plus the `superset` and `paper-ryzen-final` suites, local `reproduce.py check --suite paper-ryzen-final` green, and exact `git tag` + `git push` + Ryzen 5800X run commands presented to Scott.
