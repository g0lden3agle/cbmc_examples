# X2C proofs, NaN-tolerant harness variant: all solvers (done)

**Question.** With the NaN-payload gap removed, how do SMT solvers using the SMT-LIB FloatingPoint theory (Bitwuzla, MathSAT, z3, cvc5) compare with bit-precise CBMC, bit-precise Bitwuzla and the fork on all 10 UAV proofs? In the default harnesses 8 of the 10 assert bit-exact NaN payloads, which FP theory cannot express ([../smt-solvers](../smt-solvers/README.md), finding 1).

**Variant** (cbmc_examples, uncommitted; Scott approved 2026-12-18: "add the NaN-tolerant harness variant behind a flag"). `make UAV_NAN_TOLERANT=1` builds with `-DUAV_NAN_TOLERANT` into `gotos-nan-tolerant/`; `run_bench.py --nan-tolerant` uses those gotos and refuses the default results file. Every state register and block output is coupled with `uav_fp_same` (same bits, or both NaN) instead of `uav_bits_same`, both in the post-state assertions and in the pre-state set-up (`UAV_REG_SAME`, `UAV_REG_COUPLE` in `test/cbmc/include/uav_fp_compare.h`; the 19 further registers in `mbd_uav_set_coupled_state()`; the copies in the uav_03/04/05 block harnesses). Inputs stay shared. This is a weaker property: "equal up to NaN payload before the step, equal up to NaN payload after it".

**Default build unchanged.** All 11 affected default gotos (uav_02–05, 10–16) were rebuilt into a scratch folder after the change; `cbmc --show-goto-functions` output is identical to the gotos every earlier benchmark used, apart from source locations and assertion texts. All 14 UAV proofs build in the variant.

**Protocol** ([run_queue.sh](run_queue.sh), [run.out](run.out); starts when ../share-float-ops finishes).
0. Non-vacuity: the washout regrouping mutant (`mutant_proof.sh`'s own example) on uav_04 in the variant, FP-theory Bitwuzla, assertion 1. A real rounding difference, so FAILED is expected.
1. The 10 UAV proofs: Bz, Ms, Z3, Cv (FP theory, SMT2-fix build), then bit-precise references Bzb, D, Ruc (07:37–12:44). The references also check that the variant property holds bit-precisely: the weaker pre-state might in principle expose code that depends on a NaN's payload or sign. 900 s, `-j2`, `-m 2000`, MiniSat for the SAT-based configs.

**Result, step 0** (07:37): FAILED on `UAV_REG_SAME(y, blk.Out)` as expected ([mutant-washout-Bz.log](mutant-washout-Bz.log)), so FP-theory Bitwuzla on the variant does find a real rounding bug.

**Result, step 1** ([results.md](results.md), [results.json](results.json), [logs/](logs/); wall time in s, including about 60 s of symbolic execution on the step proofs; single runs, `-j2`; TO = 900 s; mem = ERROR at peak RSS 1.93 GB, i.e. the 2 GB limit, z3 prints nothing; OOM = killed at the limit):

| proof | Bz | Ms | Z3 | Cv | Bzb | D | Ruc |
|---|---|---|---|---|---|---|---|
| uav_02 math blocks | ✓ 1 | ✓ 3 | ✓ 27 | ✓ 8 | ✓ 0 | TO | ✓ 103 |
| uav_03 PI | ✓ 395 | TO | ✓ 20 | TO | ✓ 325 | ✓ 1 | ✓ 1 |
| uav_04 washout | ✓ 464 | TO | TO | TO | ✓ 145 | ✓ 0 | ✓ 0 |
| uav_10 step, modes | ✓ 120 | ✓ 64 | ✓ 108 | ✓ 65 | ✓ 67 | ✓ 64 | ✓ 65 |
| uav_11 step, filters | TO | ✓ 76 | TO | ✓ 79 | TO | ✓ 67 | ✓ 66 |
| uav_12 step, rudder | TO | TO | ✓ 151 | TO | TO | ✓ 68 | ✓ 64 |
| uav_13 step, EKF | TO | TO | mem 75 | OOM | TO | TO | TO |
| uav_14 step, GPS | TO | TO | TO | TO | TO | ✓ 90 | ✓ 414 |
| uav_15 step, lateral | TO | TO | TO | TO | TO | ✓ 91 | ✓ 119 |
| uav_16 step, longitudinal | TO | TO | TO | TO | TO | ✓ 86 | TO |
| **proved** | 4 | 3 | 4 | 3 | 4 | 8 | 8 |

Same configs on the default harness, for comparison (default → variant; Bz/Ms/Z3/Cv/Bzb from [../smt-solvers](../smt-solvers/README.md), D and Ruc from [../refine-congruence](../refine-congruence/results.md)):

| config | default harness | variant | changes |
|---|---|---|---|
| Bz (FP) | 2 proved, 4 F† | 4 | PI, washout F† → ✓; filters, rudder F† → TO |
| Ms (FP) | 2 proved, 2 F†, 4 E-gv | 3 | filters E-gv → ✓; PI, washout F† and GPS, lateral, longitudinal E-gv → TO |
| Z3 (FP) | 2 proved, 4 F†, 2 mem | 4 | PI, rudder F† → ✓; washout, filters F† → TO; GPS mem → TO |
| Cv (FP) | 2 proved, 2 F† | 3 | filters F† → ✓; washout F† → TO |
| Bzb | 6 | 4 | washout 0 → 145 s; filters 74 s, rudder 158 s → TO |
| D | 9 | 8 | EKF 216 s → TO; the rest proved again |
| Ruc | 7 | 8 | GPS TO → 414 s |

**Findings.**
1. **No spurious verdicts.** 0 FAILED and 0 model-query ERRORs in 70 runs. Every default-harness F† and E-gv was the NaN-payload gap: on the variant each one is either proved or times out. A fast default-harness "failure" says nothing about how hard the real proof is: Bz went from F† in 1 s to ✓ in 395 s on PI, and from F† in 70 s to TO on filters.
2. **FP-theory solvers, now comparable on all 10:** each proves 3 or 4. Together they prove 6/10 (math, PI, washout, modes, filters, rudder). None proves EKF, GPS, lateral or longitudinal. No single FP solver dominates: z3 is the only one to prove rudder and the fastest on PI (20 s); MathSAT and cvc5 prove filters; Bitwuzla proves washout.
3. **FP theory gives Bitwuzla nothing here.** Bz and Bzb prove the same 4 proofs, and bit-blasting by CBMC is as fast or faster (washout 145 s vs 464 s, PI 325 s vs 395 s).
4. **CEGAR with lazy congruence is still ahead:** D and Ruc prove 8/10 each, 9/10 together. Only they prove GPS, lateral and longitudinal, in 86–414 s. Math blocks remain the FP solvers' and Bitwuzla's case (0–27 s vs Ruc 103 s, D TO).
5. **EKF is open on the variant.** No config proves it in 900 s. D proves the default-harness EKF in 216 s but not this one; at the timeout its CNF had 1.2 M variables and 5.1 M clauses ([logs/uav_13_step_ekf/D.log](logs/uav_13_step_ekf/D.log)). The variant's property neither implies nor is implied by the default one (weaker pre-state, weaker post-state), so the bit-precise check of the variant covers 9/10 proofs, not EKF. *(Note, 2026-12-18 overnight: with a 3600 s budget D-cad proves it in 1956 s, while D still times out; so the variant has a bit-precise proof for all 10, EKF at 3600 s. See [../nan-tolerant-ekf](../nan-tolerant-ekf/README.md).)*
6. **The weaker pre-state cuts both ways for the bit-precise configs.** It costs Bzb 2 proofs (filters, rudder) and D 1 (EKF), and gains Ruc 1 (GPS). The D step-proof times are lower on the variant (GPS 143 → 90 s, lateral 178 → 91 s), but most of that is symbolic execution (modes, which has no solver work, also went 89 → 64 s; D's default numbers come from the committed X2C benchmark, an earlier run). *(Note, 2026-12-19 overnight: that benchmark ran 3 in parallel (`-j 3`); repeated at `-j2`, default-harness D takes GPS 82–83 s, lateral 101–103 s, modes 63–65 s ([../repeats](../repeats/README.md)), so most of the "lower on the variant" difference was the parallelism setting, not the harness.)* Solver times alone are close (GPS 28 → 24 s, longitudinal 31 → 27 s) except lateral (61 → 24 s).

**For the paper.** Report both harnesses. The default harness is the property that matters for the controller (bit-exact, NaN payloads included); only bit-precise methods can check it. The variant is the fair harness for comparing against FP-theory solvers. On it, the best SMT solver proves 4/10 and all four together prove 6/10, against 8/10 for each CEGAR configuration. Caveats: single runs under `-j2`, one machine, 900 s; differences under about 2× are not significant; MiniSat for the SAT-based configs.

*Decision, Scott, 2026-12-19:* the variant's bit-precise column reports 9/10 at the uniform 900 s, with a footnote that EKF is proved by D-cad in 1956 s with a 3600 s budget ([../nan-tolerant-ekf](../nan-tolerant-ekf/README.md)).
