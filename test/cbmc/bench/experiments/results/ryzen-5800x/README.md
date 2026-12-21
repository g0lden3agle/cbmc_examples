# Runs from a second machine (Ryzen 7 5800X): the open cells, and the `all` suite at the reference limits

**Question.** What do the cells that the reference machine could not settle do on a faster machine with more memory, and do any verdicts disagree with the reference?

**Source.** `~/Downloads/runs.tar.gz` (sha256 in [source.sha256](source.sha256)), made by Scott on his second machine by following `~/cbmc_examples/test/cbmc/bench/RUNBOOK.md`. Imported unchanged on 2026-12-20; the merged `machine.md` and `results.json` of each run are in [test/cbmc/bench/runs/](../../../runs/) (the per-part `raw/` files and the empty 1337 attempt stayed in the working folder). Comparisons were made here with `reproduce.py compare --suite <suite> <results.json>` against the committed reference: [compare-quick.txt](compare-quick.txt), [compare-open.txt](compare-open.txt), [compare-all.txt](compare-all.txt).

**Machine** ([machine.md](../../../runs/Ryzen-7-5800X-8-8c16t-30g-20261219-1411/machine.md)): AMD Ryzen 7 5800X, 8 cores / 16 threads, 30.3 GiB RAM, Ubuntu 26.04.1, Linux 7.0, powersave governor. The cbmc binaries were built by `reproduce.py` from the same source commits as the reference: fork 9cfe6859de, lazy congruence b9dcf50190, prototype v5 26410a4c15, SMT2 fix df98409328, release 6.11.0. Bitwuzla 0.11.1, z3 4.13.3, cvc5 1.3.2, MathSAT 5.6.20. cbmc_examples at b17b296.

| Run folder | Suite | Limits | Jobs | Runs | Verdicts |
|---|---|---|---|---|---|
| `…-20261219-1337` | quick | | | 0 | empty: the attempt that failed in `make goto` before b17b296 (LOG 13:56); kept only for completeness |
| `…-20261219-1357` | quick | 900 s, 2000 MB | 8 | 22 | 22 SUCCESS |
| `…-20261219-1411` | open | **3600 s, 8000 MB** | 3 | 39 | 7 SUCCESS, 23 TIMEOUT, 2 OOM, 7 ERROR |
| `…-20261220-0819` | all | 900 s, 2000 MB | 8 | 460 | 209 SUCCESS, 204 TIMEOUT, 13 OOM, 22 ERROR, 12 FAILED |

## Conclusions

1. **No verdict disagrees with the reference** (no `!!` in any comparison). All 12 FAILED cells are the known FP-theory NaN-payload counterexamples (Bz, Cv, Ms and Z3 on PI, washout, filters and rudder). The reference has the same 12 FAILED cells.
2. **Speed.** On the quick suite at `-j8`, wall time is 0.30× the reference (geometric mean; median 0.28, range 0.23–0.49, n = 19). On the `all` suite it is 0.45× (median 0.49, range 0.24–0.80, n = 119), because 8 parallel long runs share the memory bandwidth. So at the same 900 s limit this machine searches roughly 2–4× further than the reference. **A cell that it proves within 900 s but the reference timed out on is a speed result, not a new capability.**
3. **The open suite (3600 s, 8 GB) settled 7 of the 39 cells.** All 7 are FOC cones with real `*` and `/`:

   | Cone, real arithmetic | Ax-cad | Bzb | Ruc-cad |
   |---|---|---|---|
   | foc_04_filters | **✓ 1158 s** | **✓ 1838 s** | TO |
   | foc_10d_step_clarke | **✓ 2545 s** | **✓ 789 s** | **✓ 1887 s** |
   | foc_10f_step_park | **✓ 2482 s** | TO | TO |
   | foc_12c_step_qloop | TO | **✓ 384 s** | TO |
   | foc_11a_step_invpark | TO | TO | TO |
   | foc_14_step_vlim | TO | TO | TO |

   (TO = 3600 s.) These are 4 of the 6 cones that ../foc-real-sweep left open (filters, Clarke, Park, qloop). The other two, invpark and vlim, are proved in 2–4 s by the fork's lazy congruence with the crosswise (commuted-operand) lemma (X1b, `cbmc_examples/test/cbmc/bench/experiments/results/x1b-lazy-commutative`). **So every one of the 20 FOC cones now has a real-arithmetic proof from some configuration.** The four new proofs are slow. Upstream + congruence (Ruc-cad) proves only Clarke; D was not in this pass (the open suite's real-arithmetic part runs Ax-cad, Bzb and Ruc-cad).
4. **Still open at 3600 s / 8 GB:** foc_10_step_modes with the hand UF table (A, D, Ruc time out instead of the reference's 2 GB OOM; Ap-cad and Ax-cad still OOM, after 21 s at 7.4 GB; Bzb ERROR, see below), foc_10b_step_idq under all 5 configs, and the SMT solvers on the UAV step proofs. With the extra memory, Cv and Cvb on EKF, Z3 on GPS and Z3b on filters now time out instead of OOM/ERROR. The other Z3/Z3b cells still fail on memory.
5. **New SUCCESS cells in `all` at the reference limits (900 s), the speed effect from item 2:**
   - foc_11_step_invpark_clarke with the hand UF abstraction: A 669 s, D 783 s, Ruc 513 s (reference: TO). Ap-cad 134 s and Ax-cad 129 s (reference: 265/270 s). With real arithmetic, still TO under all 5 configs.
   - uav_02_math_blocks D 489 s, and the same 494 s on the NaN-tolerant variant (reference TO, also at `-j2`: ../repeats/j2-missing).
   - uav_03_pi_block C-cad 528 s, C1-cad 525 s; uav_12_step_rudder C-cad 679 s, C1-cad 690 s.
   - uav_12_step_rudder Bz on the NaN-tolerant variant, 531 s.
   - Cells the reference proved and this machine did not: none.
6. **FOC suite (Au, release 6.11.0 + MiniSat, all 46 proofs; there is no JSON reference):** 42 SUCCESS. foc_02l_mul_commutes and foc_10b TIMEOUT. foc_10_step_modes OOM at 2 GB, as in `bench/foc_results_minisat.md`. foc_30_hand_ub_strict OOM after 493 s; in that table it was TIMEOUT at 900 s, so this machine gets further and then runs out of memory.

## The ERROR cells (29: 9 + 7 out of memory, 4 E-gv, 9 Msa): all from external SMT solvers, none is a counterexample

Every ERROR run reports a "Runtime Solver" time. That is CBMC's timer around the external solver process, so it measures how long the solver ran before it failed, not a finished check. In every case the solver printed nothing, and CBMC reports a bare `VERIFICATION ERROR` with every assertion marked ERROR. This is the silent-failure behaviour in ../smt2-solver-crash. Peak RSS (GNU time `%M`) and the configuration separate three known causes:

| Cause | Cells | Evidence |
|---|---|---|
| Solver out of memory (z3, Bitwuzla) | 9 at 2 GB: Z3b filters, rudder, EKF, GPS, lateral, longitudinal; Z3 EKF (both harness variants), GPS. 7 at 8 GB: Z3b rudder, EKF, GPS, lateral, longitudinal; Z3 EKF; Bzb foc_10_step_modes | Peak RSS is 90–98% of the limit at 2 GB (1.80–1.97 GB) and 87–97% at 8 GB (6.9–7.7 GB). The limit is `ulimit -v` (address space), so an allocation can fail while RSS is still below it. The Bzb cell peaks at 5.95 GB (74%); ../foc-bitwuzla saw Bitwuzla's `bad_alloc` on this cell at 2 GB. Since these logs carry no message, these cells are *probably* out of memory, not confirmed |
| MathSAT answered sat, then CBMC's model query failed ("E-gv") | Ms on filters, GPS, lateral, longitudinal (default harness) | Finding 6 in ../smt-solvers: the same 4 cells, low RSS (0.1–0.45 GB). On the NaN-tolerant variant these cells time out instead |
| MathSAT ACDCL `unimplemented` | Msa on 9 proofs (all but PI) | Solver time ≤ 0.12 s; the reference has `unimplemented` on the same 9 (expected per the RUNBOOK) |

## Caveats

- Single runs. A 3600 s cell's time says only that the proof exists. Do not compare these times with the reference's 900 s cells.
- The open suite ran 3 jobs and `all` ran 8 jobs on 8 cores. The `all` times include interference between parallel runs, which the reference (`-j3` on 4 cores) has too.
- Any number from here that goes into the RFC, a PR or the paper must say "second machine, 3600 s, 8 GB" (or "900 s, 2–4× faster machine").
