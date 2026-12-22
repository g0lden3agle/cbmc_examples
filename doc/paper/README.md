# `doc/paper/` — Research Paper Workspace (`LaTeX` $\to$ `PDF`)

This directory holds the `LaTeX` source, auto-generated benchmark tables, and compiled `PDF` for the study's paper, backed by the frozen **`paper-v1.0`** dataset in `cbmc_examples` and the **`paper-v1/*`** tags in `meowFlute/cbmc` (plus post-freeze commit `47639f8d83` on `cand/upstream-superset`, which splits crosswise congruence out of `--refine-congruence` into opt-in `--refine-congruence-comm`).

---

## 1. Dual Role of the Paper

1. **Peer-Reviewed Publication (Independent Researcher):** A rigorous empirical and algorithmic study of basis selection, abstraction refinement, and equivalence verification across three embedded controller families (**Blinky** Q15/Q30, **FOC** 46-proof Q31 motor control, **UAV** Float32 flight controller + attitude EKF), backed by a single-command reproduction artifact (`test/cbmc/bench/reproduce.py`).
2. **Authoritative Reference for MBD-to-Hand-Code Verification Agents & Skills:** A concrete playbook telling an engineer (or an automated MBD $\to$ C refactoring skill driving `cand/upstream-superset`) *how to structure compositional equivalence proofs*, *how to diagnose unproved miters offline before tuning solver flags*, and *which solver flags to enable—or keep off—for each arithmetic regime*.

---

## 2. Final Empirical Thesis (Aligned With `paper-v1.0`)

**Working Title:** *Basis Selection and Abstraction Trade-offs in Bit-Precise Equivalence and Numerical Model Checking: Three Embedded Controller Case Studies in CBMC*

The full experimental matrix (`X0–X7`, `X1b`, `L1–L3`, `cand/upstream-superset`, and the 592-cell Ryzen 7 5800X `paper-v1` run) replaced our initial simplified dichotomy with four sharper findings:

### Finding 1 — Congruence Isn't Free: Witness-Collision Trade-offs in Lazy Ackermannization
- **Why congruence dominates isomorphic miters:** Model-generated (X2C) and refactored hand C code compute the same operations on equal intermediate signals behind different control-flow/SSA nodes. Syntactic hash-consing (`--share-float-ops`, `2/10` $\to$ `6/10` UAV with CaDiCaL) only merges identical operand literals; witness-driven lazy congruence (`--refine-congruence`, `--refine-dyadic`) recovers semantic equalities across distinct SSA literals.
- **Why crosswise commutative congruence has a real cost:** Unlike syntactic DAG sharing, lazy congruence fires on *accidental value coincidences in spurious SAT models*. On `uav_13_step_ekf` (~350 float operations, zero commuted equivalent products), sorting `(op0_value, op1_value)` widens collisions across unrelated Jacobian axes, emitting valid-but-useless 64-bit conditional equalities that steer CaDiCaL from `68` to `71` full-multiplier fallbacks (`+79k` clauses) and flip **`119 s` (`181–191 s` local) `SUCCESS` $\to$ `> 900 s` `TIMEOUT`** (and flip NaN-tolerant `uav_13_step_ekf` under `D-cad` from `1956 s` $\to$ `> 3600 s` `TIMEOUT`, and `Ruc-cad` `7/10` $\to$ `Rucc-cad` `6/10` losing `uav_15_step_lateral`). Even ordered lazy congruence slows `uav_02_math_blocks` under MiniSat (`3.2 s` $\to$ `489 s`).
- **Operational rule (implemented on `cand/upstream-superset` `47639f8d83`):** Crosswise commutative matching must be **scoped/opt-in** (`--refine-congruence-comm` under `--refine-arithmetic`; toggleable via `--no-dyadic-lazy-commutative` under `--refine-dyadic`), and on classic integer refinement it requires delayed integer point lemmas (`--refine-int-point`) so 64-bit multipliers are not bit-blasted on Iteration 1 before congruence lemmas act (`Rucc-cad` `14/20` vs. `Rucci-cad` `18/20` FOC cones).

### Finding 2 — Three Arithmetic Regimes, Three Winning Bases
1. **Float32 Equivalence Miters (`UAV`, 14 obligations):**
   - Dyadic intervals are *not* required here (`L3`): classic point-lemma refinement + ordered congruence + loop heuristics (`--max-node-refinement 24`, `--refine-trivial-bypass`, `--refine-topo-taint`) proves `9/10` hard obligations under CaDiCaL (`Ruc-gap-cad`, including EKF in `119 s` and GPS in `57 s`) and `10/10` across flag subsets (`m24+tt` proves longitudinal in `76 s`), while `--refine-dyadic` with MiniSat (`S-dyadic` / `XD-comm`) proves **`13/14` total / `10/10` hard obligations in a single configuration**.
2. **MSB-Truncated Q31 Fixed-Point Miters (`FOC`, 46 UF proofs + 20 real-arithmetic cones + 3 monoliths):**
   - Crosswise congruence + integer point delay cracks commuted transforms (`park`, `invpark`, `vlim`) in **`1–3 s`** where Bitwuzla and eager sharing time out at `3600 s`.
   - On cones with differing `INT32_MIN` negation/saturation wrappers (`foc_04_filters`, `foc_10d_step_clarke`, `foc_12c_step_qloop`) and the combined monolith `foc_11_step_invpark_clarke`, **MSB-first dyadic intervals + CaDiCaL (`S-dyadic-cad` / `XD-comm-cad`) win outright**—proving **`20/20` real-arithmetic cones within `900 s`** (`filters` `292 s`, `clarke` `421 s`, `qloop` `98 s`) and **`foc_11` real arithmetic in `138 s` (`73 MB` RSS)**, whereas classic refinement (`S-refine-cad`, `Rucci-cad`) times out on `filters` even at `3600 s` and 2-adic LSB slices (`X3`) regress `park` `3 s` $\to$ `37 s` because `>> 31` consumes MSBs.
3. **Range, IIR, & `<math.h>` Transcendental Enclosures (`dyadic_refinement` suite):**
   - Where no paired circuit exists (`congruence_hits = 0`), **1D/2D MSB dyadic MRA ($M=1$ Haar + $M=2$ shift-and-add linear wavelets + $\pm u\text{ ULP}$ target-`libm` lowering)** provides completeness and $1.4\times\text{–}11.1\times$ speedups where stock CBMC `math.c` stubs fail.

### Finding 3 — Offline Diagnostic Basis Selection & Narrow-Miter Point Basis
- **Offline Trace Relation Mining (`X5`):** Sampling $10^4$ native C executions per cone refuted linear recombination (`H18`) in minutes, explained why $\mathbb{Z}_{2^w}$ polynomial and shift normal forms (`X1`, `X2`) flip zero FOC cones despite beating Bitwuzla on SSA-split binomials, and pinpointed the 4 commuted products that motivated `X1b` / `L2`.
- **Exhaustive Bit-Parallel CNF Simulation (`X6`, the "Point Basis"):** 256-way bit-parallel unit propagation on CBMC's own emitted CNF proved `_Float16` `mul` commutativity across all $2^{32}\times 5$ rounding-mode pairs (~7–9 min/mode) where CaDiCaL timed out at `900 s`, uncovering the upstream `ROUND_TO_AWAY` overflow bug.

### Finding 4 — CEGAR Non-Monotonicity, Mandatory Proof Craft (`CS9`), & Upstream Defects
- **Non-monotonicity:** In CEGAR over CDCL, adding sound clauses (crosswise congruence, trivial bypass, flat IEEE class lemmas `X4`) or switching MiniSat $\leftrightarrow$ CaDiCaL alters witness sequences non-monotonically; coarse abstractions intended to run first (`H17`) require a *separate stage*, not extra clauses in one SAT call.
- **Compositional cuts (`CS9`):** Even at `3600 s / 8 GB` on an 8-core Ryzen 7 5800X, uncut full-step monoliths (`uav_20`, `foc_10`, `foc_10b`) defeat every CBMC configuration and external SMT solver (Bitwuzla, cvc5, MathSAT, Z3). Two-sided cuts and cone splitting are non-negotiable.
- **Validation & bug-finding:** Integrating the 16-commit (+ `47639f8d83`) `cand/upstream-superset` stack passed `673/673` unit tests (`15.1M` assertions), `1,379/1,379` CORE regressions, and `75/75` `Float*` differential checks across 4 modes on two machines, exposing **6 upstream CBMC bugs** (`doc/upstream-drafts/issue-01..06`).

---

## 3. Decision Matrix for an MBD $\to$ Hand-C Refactoring Skill (`cand/upstream-superset` @ `47639f8d83`)

| Step / Obligation Type | Recommended Action / Flags | Why |
|---|---|---|
| **0. Harness Architecture** | `--slice-formula --no-standard-checks`, assumption-free stubs, per-subsystem output cones, **two-sided cuts** at state/estimator boundaries; separate UB proof (`--signed-overflow-check --nan-check ...`) on hand C alone | Uncut monoliths (`>500k` vars) OOM/TO in every SAT & SMT solver (`CS9`) |
| **1. Unproved Cone Triage** | Run native trace miner (`test/cbmc/bench/theory/x5/`) on $10^4$ random inputs | Instant check for real bugs vs. commuted products vs. `INT32_MIN`/clamp differences (`X5`) |
| **2a. Float32 Miter (no commuted ops)** | `--refine-dyadic` *(MiniSat)* **or** `--refine-arithmetic --refine-congruence --refine-int-point --max-node-refinement 24 --refine-trivial-bypass --refine-topo-taint --sat-solver cadical` *(keep `--refine-congruence-comm` OFF!)* | Proves `13/14` UAV (`S-dyadic`) and `uav_13_step_ekf` (`119–191 s`) without crosswise witness-collision blowup |
| **2b. Q31 / Fixed-Point Miter (`>> 31`, commuted ops or clamp wrappers)** | `--refine-dyadic --share-float-ops --share-commutative --sat-solver cadical` *(or `--refine-arithmetic --refine-congruence --refine-congruence-comm --refine-int-point --sat-solver cadical`)* | Proves `20/20` real-arith FOC cones + `foc_11` real monolith (`S-dyadic-cad`), `1–3 s` on commuted Park/invPark/vlim |
| **2c. `<math.h>` / Range / IIR Bounds** | `--refine-dyadic --dyadic-libm-ulp 2` (`0` for CR-libm) | Sound 1D/2D Haar + $M=2$ shift-and-add linear wavelets (`1.4–11.1×` faster; complete without polynomial circuits) |
| **2d. Narrow ($\le 32$-bit) Operator Lemma** | 256-way bit-parallel CNF simulation (`unit/solvers/floatbv/fmul_symmetry.cpp` pattern) | Complete truth-table decision procedure in minutes when CDCL stalls on small multiplier miters (`X6`) |

---

## 4. Target Venue Survey & Formatting Strategy (Independent Researcher, $0 Budget)

Because conferences typically require paid author registration + in-person travel ($1,000–$2,500), **peer-reviewed journals (paired with an arXiv / GitHub preprint) are the strongest primary fit** for an independent researcher who also wants a thorough 25–30 page case-study reference without cutting practical details to fit a 9–15 page cap:

| Venue | Type & Length | Author Cost | Fit & Notes |
|---|---|---|---|
| **1. *Int. J. on Software Tools for Technology Transfer* (`STTT`, Springer)** | Hybrid Journal; **10–20 double-col pages** (~25–35 single-col pages) | **$0 APC** (subscription track; Green OA preprint allowed on arXiv/GitHub) | **Top journal match.** Published both CBMC `bv_refinement` [Bryant et al. 2009] and `AMulet2` [Kaufmann & Biere 2023]. Explicitly welcomes tool extensions, empirical ablations, and reproducible industrial-style artifacts. |
| **2. *Logical Methods in Computer Science* (`LMCS`)** | **Diamond Open-Access** overlay journal on arXiv (`cs.LO` / `cs.SE`); no hard page cap (typically 20–35 pp.) | **$0 APC, $0 reader fee** (CC-BY, author keeps copyright) | Zero cost to publish *or* read; no travel. Requires posting LaTeX to arXiv first (first-time independent authors may need a 1-click arXiv `cs.LO`/`cs.SE` endorsement). |
| **3. *Formal Methods in System Design* (`FMSD`, Springer)** or ***Science of Computer Programming* (`SCP`, Elsevier)** | Hybrid Journals; 20–35 pages | **$0 APC** (subscription track; Green OA preprint allowed) | `FMSD` published floating-point ACDCL [Brain et al. 2014]; `SCP` has dedicated *Formal Techniques* and *Software Verification* tracks. |
| **4. *FMICS* / *NFM* / *FMCAD* (Conferences)** | `NFM`: 16p LNCS + refs *(Jan 4/11, 2027 deadline!)*; `FMICS`: 15p LNCS + refs; `FMCAD`: 9p IEEE 2-col + refs | $0 page fee, **but requires conference registration + travel** | `NFM` (aerospace UAV + EKF) and `FMICS` (industrial controllers) are bullseye thematic matches if you decide you want to attend a conference in person. |
| **5. *NSV* (Numerical Software Verification) or *SMT Workshop*** | CAV/FLoC workshops (`CEUR-WS` / `EPTCS`, 6–15p) | Low workshop fee (occasionally hybrid) | Great low-friction community feedback venues for a focused 8–10 page excerpt (e.g., `X5`+`X6` or `--refine-dyadic` `<math.h>` wavelets). |

### Formatting Decision for `doc/paper/`
- Author the paper in **clean, class-agnostic modular `LaTeX`** (`sections/*.tex` + scripted `tables/*.tex` + `refs.bib`) under a **two-column or clean technical-article master (`main.tex`)** sized for **STTT / LMCS / arXiv (~22–28 pages)** so nothing needed by your future MBD-to-hand-code agents is left on the cutting-room floor, while keeping macros portable so swapping `\documentclass` to Springer `sn-jnl`/`svjour3`, `lmcs`, or `llncs` takes minutes.

---

## 5. Planned Section Outline & Evidence Map

```text
doc/paper/
├── README.md          # Thesis, operational skill matrix, venue guide, & outline
├── future-work.md     # Post-paper-v1 open directions (staged H17, clamp atoms, H15, lifting monitors)
├── Makefile           # Reproducible latexmk build + generate_tables.py from frozen JSONs
├── scripts/
│   └── generate_tables.py  # Reads test/cbmc/bench/runs/**.json -> tables/*.tex (zero hand-copied numbers)
├── main.tex           # Master LaTeX file
├── sections/
│   ├── 01_intro.tex        # Motivation (MBD -> hand C equivalence, bit-precise miters vs numerical bounds), contributions
│   ├── 02_background.tex   # CBMC, bv_refinement, CEGAR, EUF congruence, MRA / dyadic scaling & linear wavelets
│   ├── 03_corpus.tex       # Blinky (Q15/Q30), UAV (Float32 + EKF), FOC (Q31, 46 proofs), compositional cuts (CS9), mutants
│   ├── 04_diagnostics.tex  # Offline trace relation mining (X5) & 256-way CNF point-basis verification (X6)
│   ├── 05_methods.tex      # Eager sharing (B1/B2), refinement congruence & int-point/loop heuristics (C1-C4), dyadic MRA + <math.h> ULP + M=2 wavelets (D1-D4)
│   ├── 06_evaluation.tex   # Multi-machine evaluation (2-core ref + Ryzen 7 5800X paper-v1.0), SMT baselines, the EKF crosswise trade-off
│   ├── 07_negatives.tex    # Controlled negatives: Z_{2^w} polynorm (X1), shift rule (X2), 2-adic LSB (X3), flat IEEE class lemmas (X4)
│   ├── 08_defects.tex      # Six upstream CBMC bugs uncovered (issues 01-06) + 1,379-test CORE & differential validation
│   └── 09_conclusion.tex   # Operational decision guide for refactoring workflows & future work (staged H17, Sweldens monitors)
├── tables/            # Auto-generated LaTeX booktabs tables
└── refs.bib           # Consolidated BibTeX bibliography
```

## Future Work & Open Directions

See [future-work.md](future-work.md) for the structured list of open hypotheses (`H17` staged class miter, `INT32_MIN`/PI congruence atoms, full `H15` quotient/remainder on restructured filters, harness-level Sweldens integer lifting monitors, `H9` modular loop acceleration, and post-paper upstream rollout).
