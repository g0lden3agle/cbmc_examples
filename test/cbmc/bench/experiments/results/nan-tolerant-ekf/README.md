# NaN-tolerant EKF at 3600 s, D and D-cad (E6, overnight 2026-12-18; done)

**Question.** On the NaN-tolerant harness variant no config proved `uav_13_step_ekf` in 900 s ([../nan-tolerant](../nan-tolerant/README.md), finding 5), so the bit-precise check of the variant covered 9/10 proofs. With a 3600 s budget, does the fork (D = MiniSat, D-cad = CaDiCaL) prove it?

**Setup.** [run.sh](run.sh), [run.out](run.out); 2026-12-18 22:12–23:12. `~/cbmc-lazy-congruence` builds (`--refine-dyadic`, lazy congruence; `build/` for D, `bench-cadical/` for D-cad), existing `gotos-nan-tolerant/` (`--no-goto`), cbmc_examples `f0b557d` with Scott's uncommitted NaN-tolerant variant. 3600 s, `-m 2000`, `-j2`. From 22:13 to 22:19 a low-priority (`nice -n 19`) single-job compile of the prototype (E4's v6 build) shared the machine; times are therefore slightly pessimistic for that window.

**Result** ([results.md](results.md), [results.json](results.json), logs in [logs/uav_13_step_ekf/](logs/uav_13_step_ekf/); single runs):

| | D (MiniSat) | D-cad (CaDiCaL) |
|---|---|---|
| verdict | TO at 3600 s | **✓ SUCCESS, 1956 s** (solver 1873 s, symex 81 s) |
| SAT calls (lines "N variables, M clauses") | 770 | 440 (log: `Total iterations: 440`) |
| spurious-counterexample lines | 5,121 | 2,615 |
| first CNF | 169,643 vars / 378,120 clauses | 169,643 / 384,564 |
| last CNF | 1,396,220 / 5,942,296 (at the timeout) | 1,083,516 / 4,764,436 |
| peak RSS | – (killed) | 1,149 MB |

D-cad's final statistics line: `float=362, pure_dyadic=207, circuit_fallback=155, congruence_hits=11, lazy_congruence_lemmas=3071` ([D-cad.log](logs/uav_13_step_ekf/D-cad.log)): 155 of the 362 float operations ended in their exact circuit.

**Findings.**
1. **The NaN-tolerant EKF is provable: D-cad proves it in 1956 s.** With this, every one of the 10 UAV proofs has a bit-precise proof on the NaN-tolerant variant (9 at 900 s in [../nan-tolerant](../nan-tolerant/README.md), EKF here at 3600 s). It is far harder than the default-harness EKF (D: 216 s) and needs a 3600 s budget: about 2× the 900 s timeout used everywhere else.
2. **The SAT solver decides which fork config finishes, and the order flips between harnesses.** On the default harness D (MiniSat) proves EKF in 216 s and D-cad times out at 900 s ([../ruc-cadical](../ruc-cadical/README.md), main table). On the variant D-cad proves it in 1956 s and D times out at 3600 s. Both are single runs, and one proof, so this says only that EKF's refinement is sensitive to the SAT solver, not that either solver is better for it.
3. **D was not close.** At its timeout D had made 770 SAT calls (D-cad needed 440 in total), and its CNF had grown past D-cad's final size (5.9 M vs 4.8 M clauses): it was still refining, not in a final long SAT call.

**For the paper.** The variant's bit-precise column can now say 10/10, with EKF needing D-cad and 3600 s; report the budget next to that cell.

*Decision, Scott, 2026-12-19:* in the paper the column reports **9/10 at the uniform 900 s budget**, with a footnote that D-cad proves EKF in 1956 s with a 3600 s budget (this experiment). It replaces the 10/10 suggestion above.

Caveats: single runs, `-j2`, one machine, one proof; D-cad's 1956 s is about 2× the 900 s budget of the other cells.
