# FOC real-arithmetic screening sweep, 300 s (E5, overnight 2026-12-19; done)

**Question.** All of Scott's FOC equivalence proofs use the hand UF abstraction of products and quotients (`FOC_MUL_UF=1`). For which of them is it actually needed, and which method gets furthest without it? Until now only the three monolithic proofs had been tried with real `*` and `/`, and they fail either way ([../foc-hard](../foc-hard/README.md)).

**Setup.** [run.sh](run.sh), [run.out](run.out); 2026-12-19 00:07–02:35. 20 proofs that pass quickly with the abstraction (cone proofs 10a–15c, plus 02g, 02h, 03, 04). Baseline: Ap-cad with the abstraction. Real arithmetic (`run_bench.py --foc-real-arith`, Scott's uncommitted switch, gotos built into `gotos-real/`): Ap-cad (eager, CaDiCaL), Ax-cad (eager + sharing, CaDiCaL), Ruc-cad (`--refine-arithmetic --refine-congruence`, CaDiCaL), Bzb (Bitwuzla 0.11.1, bit-precise via CBMC's Boolector mode). Binary for all four: prototype `~/cbmc-bench/refine-congruence`, diff sha1 `e0d9566c5c79` = **patch v6**; only Ax-cad uses the code v6 changed, and its commutative normalisation found nothing in any of the 20 proofs (0 hits "found only by commutative normalisation" in every Ax-cad log), so these Ax-cad results are what v5 would give. **300 s screening timeout** (not 900 s), `-m 2000`, `-j2`, cbmc_examples `f0b557d`.

**Result** ([results-uf.md](results-uf.md), [results-real.md](results-real.md), logs in `logs-uf/` (not in the repository), `logs-real/` (not in the repository); seconds; single runs). No ERROR, OOM or FAILED in the 100 runs.

| proof | UF, Ap-cad | real, Ap-cad | real, Ax-cad | real, Ruc-cad | real, Bzb |
|---|---|---|---|---|---|
| foc_02g_q31_mul | ✓ 0 | ✓ 15 | ✓ 15 | ✓ 1 | ✓ 0 |
| foc_02h_q31_gain | ✓ 1 | ✓ 24 | ✓ 0 | ✓ 0 | ✓ 0 |
| foc_03_pi_block | ✓ 3 | TO | ✓ 1 | ✓ 0 | ✓ 0 |
| foc_04_filters | ✓ 14 | TO | TO | TO | TO |
| foc_10a_step_startup | ✓ 17 | TO | TO | TO | TO |
| foc_10c_step_fault | ✓ 6 | TO | ✓ 5 | ✓ 6 | ✓ 28 |
| foc_10d_step_clarke | ✓ 5 | TO | TO | TO | TO |
| foc_10e_step_trig | ✓ 78 | TO | TO | ✓ 35 | TO |
| foc_10f_step_park | ✓ 24 | TO | TO | TO | TO |
| foc_10g_step_speed | ✓ 7 | TO | TO | ✓ 207 | TO |
| foc_11a_step_invpark | ✓ 13 | TO | TO | TO | TO |
| foc_11b_step_invclarke | ✓ 3 | TO | ✓ 5 | ✓ 130 | ✓ 4 |
| foc_12a_step_radius | ✓ 2 | TO | TO | TO | TO |
| foc_12b_step_dloop | ✓ 10 | TO | TO | ✓ 155 | TO |
| foc_12c_step_qloop | ✓ 34 | TO | TO | TO | TO |
| foc_13_step_speedpi | ✓ 3 | TO | TO | ✓ 120 | TO |
| foc_14_step_vlim | ✓ 59 | TO | TO | TO | TO |
| foc_15a_step_buscomp | ✓ 2 | TO | TO | TO | ✓ 3 |
| foc_15b_step_minmax | ✓ 5 | ✓ 8 | ✓ 8 | ✓ 7 | ✓ 4 |
| foc_15c_step_duty | ✓ 13 | TO | ✓ 7 | ✓ 286 | ✓ 12 |
| **proved** | **20** | **3** | **7** | **11** | **8** |

With real arithmetic, 12 of the 20 are proved by at least one config; 8 are proved by none within 300 s.

**Findings.**
1. **The hand abstraction is needed (at 300 s) for 8 of the 20:** foc_04_filters, 10a startup, 10d clarke, 10f park, 11a invpark, 12a radius, 12c qloop, 14 vlim. With it, all 8 pass in 2–59 s. For the other 12 at least one method does without it, and for 7 of those (02g, 02h, 03, 10c, 11b, 15b, 15c) the best real-arithmetic time is within a few seconds of the abstracted one.
   *Note 2026-12-19 05:10:* at 900 s, Ruc-cad also proves 10a startup (788 s) and 12a radius (472 s), so 6 of these 8 remain unproved without the abstraction ([ruc-cad-900](ruc-cad-900/README.md)).
2. **Plain eager bit-blasting needs the abstraction almost everywhere:** Ap-cad proves 3/20 with real arithmetic. This is the baseline the methods should be measured against.
3. **Lazy congruence on `--refine-arithmetic` does best: Ruc-cad 11/20**, and it is the only config to prove 10e trig, 10g speed, 12b dloop and 13 speedpi. Its first CNF is much smaller than the eager one (foc_03: 6,091 variables / 23,138 clauses against Ap-cad's 32,120 / 164,130), because the products start abstracted. Several of its proofs take 120–286 s, close to the screening limit, so its count is the most sensitive to the 300 s choice.
4. **Sharing matters on integer products here.** Ax-cad proves 7 against Ap-cad's 3, adding 03, 10c, 11b and 15c (and 02h: 24 s → 0 s). In all four of those, integer `*` operations are shared (03: 2 of 4; 10c: 2 of 6; 11b: 2 of 4; 15c: 6 of 9), and the CNF has 23–42% fewer variables (03: 32,120 → 18,760; 10c: 81,002 → 56,260; 11b: 44,265 → 28,611; 15c: 88,281 → 67,679). Sharing alone is not shown to be the cause (shared typecasts and float multiplications change too), but this is the first FOC evidence that the eager sharing patch helps on integer arithmetic. It is v5 behaviour: v6's normalisation found nothing here.
5. **Bitwuzla (8/20) and Ruc-cad (11/20) are complementary:** Bzb alone proves 15a buscomp (3 s); Ruc-cad alone proves the four in finding 3. No single config dominates on these 20.

**For the paper.** The FOC family is no longer only negative ([../foc-hard](../foc-hard/README.md), [../foc-bitwuzla](../foc-bitwuzla/README.md)): on the smaller cone proofs, lazy congruence and sharing remove the need for the hand abstraction in 11 of 20 (12 with Bitwuzla) at a 300 s budget, where plain eager bit-blasting manages 3. A 900 s rerun of the TO cells, at least for Ruc-cad, would show how many of the 8 "need the abstraction" proofs are only slower (not done: 8 proofs × 900 s ≈ 1 h with 2 slots).

*Note 2026-12-19 05:10:* that rerun was done for Ruc-cad ([ruc-cad-900](ruc-cad-900/README.md)): 2 of the 8 are proved in 900 s (10a 788 s, 12a 472 s), so real arithmetic now reaches 14 of 20. The other 6 stay open, and 4 of them make almost no progress between 300 s and 900 s.

*Note 2026-12-19 06:53:* Ax-cad and Bzb at 900 s also time out on all 6 ([others-900](others-900/README.md)). So with real arithmetic, 6 of the 20 need the hand abstraction at 900 s with Ax-cad, Ruc-cad and Bzb. Ap-cad was not given 900 s.

**Caveats.** 300 s screening, single runs, `-j2`, one machine; "needs the abstraction" means "no config proved it within 300 s". The UF baseline used Ap-cad only.

**Update 2026-12-20 (second machine, 3600 s, 8 GB; [../ryzen-5800x](../ryzen-5800x/README.md)).** 4 of the 6 cones left open here are proved with real arithmetic: foc_04 (Ax-cad 1158 s, Bzb 1838 s), foc_10d (Bzb 789 s, Ruc-cad 1887 s, Ax-cad 2545 s), foc_10f (Ax-cad 2482 s), foc_12c (Bzb 384 s). foc_11a and foc_14 still time out under Ax-cad, Bzb and Ruc-cad at 3600 s; X1b (lazy congruence + crosswise lemma) proves both in 2–4 s. So all 20 cones now have a real-arithmetic proof from some configuration. The machine is about 2–4× faster than this one, so these times are not comparable with the 300/900 s tables above.
