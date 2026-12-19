# E5 follow-up: Ruc-cad at 900 s on the 8 FOC proofs nothing proved in 300 s (overnight 2026-12-19; done)

**Not in the plan.** This used the two slots that were left before the 06:30 cutoff. The decision and its reason are in LOG.md, 2026-12-19 04:04.

**Question.** [E5](../README.md) found 8 of the 20 cone proofs that no config proves with real arithmetic within 300 s. Do they really need the hand abstraction, or are they only slower without it? Ruc-cad was the best config at 300 s (11/20), so it gets 900 s here.

**Setup.**
- Scripts and output: [run.sh](run.sh), [run.out](run.out).
- Ran 2026-12-19 04:04–05:04.
- Config: Ruc-cad (`--refine-arithmetic --refine-congruence --sat-solver cadical`), `--foc-real-arith`, 900 s, `-m 2000`, `-j2`.
- Prototype diff sha1 `e0d9566c5c79` (**patch v6**). Ruc-cad does not use the code v6 changed. cbmc_examples `f0b557d`.

**Result** ([results.md](results.md), [results.json](results.json), [logs/](logs/); single runs, `-j2`, one machine).

| proof | UF, Ap-cad (E5) | real, Ruc-cad 300 s (E5) | real, Ruc-cad 900 s | SAT calls finished, 300 s → 900 s | first CNF (vars / clauses) |
|---|---|---|---|---|---|
| foc_04_filters | ✓ 14 | TO | TO | 0 → 0 | 42,496 / 255,050 |
| foc_10a_step_startup | ✓ 17 | TO | **✓ 788** (solver 786) | 0 → 1 | 31,193 / 109,906 |
| foc_10d_step_clarke | ✓ 5 | TO | TO | 13 → 14 | 25,971 / 84,042 |
| foc_10f_step_park | ✓ 24 | TO | TO | 52 → 52 | 20,830 / 49,170 |
| foc_11a_step_invpark | ✓ 13 | TO | TO | 49 → 50 | 17,564 / 38,004 |
| foc_12a_step_radius | ✓ 2 | TO | **✓ 472** (solver 470) | 28 → 32 | 17,816 / 45,889 |
| foc_12c_step_qloop | ✓ 34 | TO | TO | 0 → 21 | 28,876 / 95,350 |
| foc_14_step_vlim | ✓ 59 | TO | TO | 93 → 93 | 20,977 / 72,684 |
| **proved** | **8** | **0** | **2** | | |

The "SAT calls finished" column counts the `SAT checker: instance is …` lines. The 300 s values come from [../logs-real/](../logs-real/) and the 900 s values from [logs/](logs/). The first CNF is the first `variables, clauses` line of the 900 s log. No ERROR, OOM or FAILED. Peak RSS of the two proofs that passed: 92 MB and 55 MB.

**Findings.**
1. **Two of the eight are only slower without the abstraction.** Ruc-cad proves foc_10a_step_startup (788 s) and foc_12a_step_radius (472 s) with real `*` and `/`. With the hand abstraction, Ap-cad proves them in 17 s and 2 s. That is about 47× and 200× slower (788.39 / 16.76 s and 471.54 / 2.32 s, from [results.json](results.json) and [../results-uf.json](../results-uf.json)), so the abstraction is the practical choice for these two, but it is not logically needed.
2. **The other six stay open at 900 s:** 04 filters, 10d clarke, 10f park, 11a invpark, 12c qloop and 14 vlim. For 10d, 10f, 11a and 14, tripling the budget added at most one finished SAT call (table). Each sits in one hard SAT call after the same refinement steps as at 300 s, so a longer timeout alone is unlikely to help soon. foc_04 never finishes its first SAT call, which has the largest first CNF here (255,050 clauses). foc_12c does progress (0 → 21 calls), so it is the one candidate that more time might close.
3. **foc_10a is proved by its first SAT call**, before any product is refined: one call, UNSAT after 786 s. Over-approximating the products, plus the prototype's congruence, is therefore enough logically, and all the cost is in that one call. The hand UF version of the same proof takes 17 s. Why these two abstractions differ so much in cost was not investigated.
4. **Updated count for E5:** with real arithmetic, 14 of the 20 cone proofs are now proved by some config within 900 s. That is the 12 from E5 at 300 s plus these 2. Only Ruc-cad was given 900 s. The other three configs might prove more of the six at 900 s; that was not run. *(Note 2026-12-19 06:53: Ax-cad and Bzb were then run at 900 s on the six, and all 12 runs timed out ([../others-900](../others-900/README.md)). Ap-cad was not run.)*

**Caveats.** Single runs, `-j2`, one machine. Only one config at 900 s. "Needs the abstraction" now means "Ruc-cad cannot prove it in 900 s and no config can in 300 s".
