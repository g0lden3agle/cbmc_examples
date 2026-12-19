# E1: upstream `--refine-arithmetic --refine-congruence` with CaDiCaL on the 10 UAV proofs (done)

**Question.** Ruc (upstream develop + the `--refine-congruence` prototype, MiniSat) proves 7/10 UAV proofs, D-cad (the fork with lazy congruence, CaDiCaL) 9/10. CaDiCaL took eager CBMC from 2/10 to 6/10 with sharing ([../share-float-ops](../share-float-ops/README.md)). Does Ruc catch up with the fork once both use CaDiCaL? This decides the performance table of PR2 ([../../pr-drafts/01-congruence.md](../../pr-drafts/01-congruence.md)).

**Protocol.** [run.sh](run.sh), [run.out](run.out); 2026-12-18 20:28–21:00, overnight agent.
- Config Ruc-cad: `~/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc --refine-arithmetic --refine-congruence --sat-solver cadical` (CBMC 6.11.0 `231236a902-dirty`, prototype diff sha1 `d57b6ecf6af6` = [patch v5](../../patches/refine-congruence-prototype-v5.patch); the flags patches v2–v5 added are all off here, so the Ruc code path is the one of patch v1).
- Smoke test first ([smoke.c](smoke.c), [smoke.log](smoke.log)): the refinement loop reports "Running refinement loop with CaDiCaL 3.0.0", VERIFICATION SUCCESSFUL.
- 10 proofs (uav_02–04, uav_10–16), default harness, existing gotos (`--no-goto`, cbmc_examples `f0b557d`; the UAV code is unchanged since the reference runs), 900 s, `-j2`, `-m 2000`.
- Raw data: [results.json](results.json), [results.md](results.md), logs in [logs/](logs/).

**Result** (wall time in s, symbolic execution included: the step proofs spend about 63 s in symex before the solver starts; single runs, `-j2`):

| proof | **Ruc-cad** | Ruc | D-cad | D | Ax-cad |
|---|---|---|---|---|---|
| uav_02_math_blocks | **✓ 1** | ✓ 102 | ✓ 2 | TO | ✓ 14 |
| uav_03_pi_block | ✓ 1 | ✓ 1 | ✓ 1 | ✓ 1 | ✓ 243 |
| uav_04_washout_block | ✓ 0 | ✓ 0 | ✓ 0 | ✓ 0 | ✓ 0 |
| uav_10_step_modes | ✓ 64 | ✓ 66 | ✓ 123 | ✓ 89 | ✓ 71 |
| uav_11_step_filters | ✓ 66 | ✓ 64 | ✓ 67 | ✓ 115 | ✓ 352 |
| uav_12_step_rudder | ✓ 64 | ✓ 64 | ✓ 122 | ✓ 76 | ✓ 472 |
| uav_13_step_ekf | TO | TO | TO | ✓ 216 | TO |
| uav_14_step_gps | TO | TO | ✓ 140 | ✓ 143 | TO |
| uav_15_step_lateral | ✓ 186 | ✓ 115 | ✓ 281 | ✓ 178 | TO |
| uav_16_step_longitudinal | TO | TO | ✓ 152 | ✓ 144 | TO |
| **proved** | **7** | 7 | 9 | 9 | 6 |

Sources: Ruc [../refine-congruence/results.json](../refine-congruence/results.json) (2026-12-17, MiniSat); D and D-cad `~/cbmc_examples/test/cbmc/bench/results.json` (2026-12-17, `~/cbmc-lazy-congruence` builds, `-m 2200`); *(note, 2026-12-19: those runs were also `-j 3`, against `-j2` here; at `-j2` the same D/D-cad binaries are 1.4–1.9× faster on most cells, e.g. D-cad lateral 160–161 s instead of 281 s, D EKF 132–134 s instead of 216 s: [../repeats](../repeats/README.md). Counts unchanged.)* Ax-cad [../share-float-ops/results.json](../share-float-ops/results.json) (eager + sharing v5, CaDiCaL). The table was generated from these files.

Refinement activity (Ruc-cad from this run's logs; `refinement_iterations` from results.json, SAT/UNSAT = count of "SAT checker[ inconsistent]: instance is (UN)SATISFIABLE" lines, congruence = the prototype's final "Congruence: sharing hits N, lazy lemmas M" line, which is printed only when the solver finishes):

| proof | iterations (Ruc-cad / Ruc) | SAT / UNSAT calls (Ruc-cad / Ruc) | sharing hits, lazy lemmas (Ruc-cad) | peak RSS MB (Ruc-cad / Ruc) |
|---|---|---|---|---|
| uav_02 math | 9 / 10 | 3/6 / 3/7 | 1, 4 | 44 / 65 |
| uav_03 PI | 7 / 6 | 4/3 / 3/3 | 2, 6 | 22 / 23 |
| uav_04 washout | 1 / 1 | 0/1 / 0/1 | 5, 0 | 15 / 15 |
| uav_10 modes | 3 / 3 | 0/3 / 0/3 | 0, 0 | 112 / 106 |
| uav_11 filters | 10 / 11 | 3/7 / 3/8 | 18, 13 | 151 / 111 |
| uav_12 rudder | 13 / 13 | 4/9 / 4/9 | 5, 26 | 138 / 107 |
| uav_15 lateral | 45 / 42 | 28/17 / 29/13 | 1, 151 | 321 / 262 |
| uav_13 EKF (TO) | – | 29/45 / 20/45 | – | – |
| uav_14 GPS (TO) | – | 25/10 / 37/11 | – | – |
| uav_16 longitudinal (TO) | – | 33/11 / 41/9 | – | – |

At the timeout (last CNF size printed, and operations that had gone to their exact circuit, i.e. "state 10000" lines):

| proof | Ruc-cad | Ruc |
|---|---|---|
| uav_13 EKF | 702 k vars / 3.03 M clauses, 221 ops exact | 521 k / 1.81 M, 155 exact |
| uav_14 GPS | 229 k / 743 k, 51 exact | 218 k / 462 k, 52 exact |
| uav_16 longitudinal | 277 k / 1.00 M, 78 exact | 266 k / 737 k, 70 exact |

**Findings.**
1. **CaDiCaL does not close the gap to the fork.** Ruc-cad proves the same 7 proofs as Ruc; EKF, GPS and longitudinal still time out, while D-cad proves GPS (140 s) and longitudinal (152 s). Upstream + congruence stays at 7/10 against the fork's 9/10 with either SAT solver, so the remaining gap is not the SAT back end. (EKF: D proves it with MiniSat in 216 s, D-cad does not in 900 s.)
2. **The one large timing change is the math-block unit proof: 102 s → 1 s** (D-cad 2 s, Ax-cad 14 s), with the same refinement path (9 vs 10 iterations, 1 sharing hit, 4 lazy lemmas). The three step proofs that Ruc proves in ~65 s are symex-dominated (solver ≤ 1.3 s) and unchanged. Lateral went 115 s → 186 s (solver 119 s), less than 2×, single runs: not a significant difference.
3. **On the three open proofs, CaDiCaL lets refinement go further but not finish.** Each timeout ends in a SAT call after rounds of spurious counterexamples. On EKF, Ruc-cad had made 221 operations exact (Ruc 155) and the CNF had grown to 3.0 M clauses (Ruc 1.8 M): faster SAT calls mean more refinement rounds, and the formula drifts towards the eager one. The fork's extra machinery (interval lemmas, the other loop defaults listed in [../refine-congruence](../refine-congruence/README.md)) is what finishes GPS and longitudinal.
4. Memory stays small: ≤ 321 MB peak on every proved run.

**For PR2 / the paper.** The PR2 performance table can say: with MiniSat or CaDiCaL, `--refine-congruence` takes `--refine-arithmetic` from 1/10 to 7/10, and CaDiCaL makes the math-block unit proof ~100× faster; the fork (9/10) stays ahead on GPS and longitudinal regardless of the SAT solver. Caveats: single runs, `-j2`, one machine, 900 s; the reference cells come from earlier runs (Ruc, D and D-cad on 2026-12-17; D/D-cad with a 2,200 MB limit instead of 2,000).
