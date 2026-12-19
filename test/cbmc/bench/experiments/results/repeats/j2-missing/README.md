# The two D / D-cad cells E7 could not repeat, at -j2 (2026-12-19; done)

**Why.** This is Scott's Q5 decision of 2026-12-19 (LOG.md): keep E7's `-j2` repeats for the cells D and D-cad proved, and rerun the two cells they did not prove under the same setting. The committed benchmark (`~/cbmc_examples/test/cbmc/bench/results.json`, 2026-12-17) ran three at a time with `-m 2200`. In E7 that setting made the proved cells up to 1.91× slower ([../README.md](../README.md)), so a timeout there might have been a proof at `-j2`.

**Setup.**
- Scripts and output: [run.sh](run.sh), [run.out](run.out).
- Ran 2026-12-19 08:40:33–08:55:33.
- D on uav_02_math_blocks and D-cad on uav_13_step_ekf, at the same time (2 cbmc runs). 900 s, `-m 2000`, `--no-goto`, default harness, cbmc_examples `f0b557d`.
- Binaries: the `~/cbmc-lazy-congruence` builds named in [results-D.json](results-D.json) and [results-D-cad.json](results-D-cad.json).

**Result** (single runs, one machine). **Both time out again.** D's math-blocks log ([logs/uav_02_math_blocks/D.log](logs/uav_02_math_blocks/D.log)) ends while it is still refining (19,832 variables, 45,820 clauses at its last iteration). D-cad's EKF log ([logs/uav_13_step_ekf/D-cad.log](logs/uav_13_step_ekf/D-cad.log)) ends at 888,426 variables and 3,861,576 clauses, after operations fell back to their exact circuits.

| config | proof | committed (`-j 3`, `-m 2200`) | `-j2`, `-m 2000` |
|---|---|---|---|
| D | uav_02_math_blocks | TO 900 s | TO 900 s |
| D-cad | uav_13_step_ekf | TO 900 s | TO 900 s |

**So:** on the default harness, D proves 9/10 and D-cad 9/10, under either setting. The `-j 3` setting changed the times of the committed D/D-cad cells, not their verdicts. For the paper, the times can come from E7 (two `-j2` reps of every proved cell) and the verdicts from either run.
