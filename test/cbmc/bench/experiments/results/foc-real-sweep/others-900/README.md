# E5 second follow-up: Ax-cad and Bzb at 900 s on the 6 FOC proofs still open (overnight 2026-12-19; done)

**Not in the plan.** This used the two slots that were free after the other follow-ups. The decision is in LOG.md, 2026-12-19 05:24, with a time correction at 05:21.

**Question.** [ruc-cad-900](../ruc-cad-900/README.md) left 6 of the 20 cone proofs unproved with real arithmetic, but only Ruc-cad had been given 900 s. Does another method prove them with that budget?

**Setup.**
- Scripts and output: [run.sh](run.sh), [run.out](run.out).
- Ran 2026-12-19 05:21–06:52.
- Configs, both at 900 s with `--foc-real-arith`, `-m 2000`, `-j2`:
  - Ax-cad: eager with `--share-float-ops`, CaDiCaL.
  - Bzb: Bitwuzla 0.11.1 in CBMC's Boolector mode.
- Ap-cad was left out because Ax-cad proved a superset of its proofs in E5.
- Prototype diff sha1 `e0d9566c5c79` (**patch v6**), cbmc_examples `f0b557d`.
- The script deleted only the 18 `smt2_dec_*` temp files that the Bzb runs left behind; they are listed in run.out.

**Result** ([results.md](results.md), [results.json](results.json), [logs/](logs/); single runs, `-j2`, one machine): **all 12 timed out.** There was no ERROR, OOM or FAILED.

| proof | Ax-cad 900 s | Bzb 900 s | Ax-cad CNF (vars / clauses) |
|---|---|---|---|
| foc_04_filters | TO | TO | 38,063 / 228,497 |
| foc_10d_step_clarke | TO | TO | 39,068 / 145,205 |
| foc_10f_step_park | TO | TO | 87,898 / 397,829 |
| foc_11a_step_invpark | TO | TO | 80,491 / 369,431 |
| foc_12c_step_qloop | TO | TO | 50,576 / 201,610 |
| foc_14_step_vlim | TO | TO | 96,762 / 466,500 |

The CNF column is the `variables, clauses` line of each Ax-cad log. Each Ax-cad log ends with that line, so after symex the run spent its time in its single SAT call. Each Bzb log ends at "Running SMT2 QF_AUFBV using Boolector", so Bitwuzla never answered.

**Finding.** For these 6 proofs (04 filters, 10d clarke, 10f park, 11a invpark, 12c qloop, 14 vlim), none of the three methods proves them in 900 s without the hand abstraction: eager with sharing, Bitwuzla, or lazy congruence ([ruc-cad-900](../ruc-cad-900/README.md)). With the abstraction, Ap-cad proves each in 5–59 s ([../results-uf.md](../results-uf.md)). The final count for E5 is therefore 14 of 20 proved with real arithmetic and 6 that need the abstraction, at 900 s with these configs.

**Caveats.** Single runs, `-j2`, one machine, 900 s. Ap-cad, the D configs and the FP-theory SMT solvers were not tried at 900 s.
