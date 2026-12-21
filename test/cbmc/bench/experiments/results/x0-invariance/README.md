# X0: invariance of the experiment build (XD ≡ D)

**Question.** Does the experiment build (`~/cbmc-exp`, branch `exp/basis-00-infra` = `bench/dyadic-lazy-congruence` b9dcf50190, no change yet) reproduce config D exactly with every new flag off? Plan: `~/change-of-bases-theory/cbmc-experiment-plan.md` §1.3.

**Binaries.** XD = snapshot `~/cbmc-bench/exp-bins/x0/cbmc` (built 2026-12-19 14:14–14:46 from b9dcf50190, Release, MiniSat 2.2.1, ccache), `--refine-dyadic`. D = `~/cbmc-lazy-congruence/build/bin/cbmc` (the binary behind `../../../results.json`), `--refine-dyadic`.

**Commands** (2026-12-19, cbmc_examples `exp/basis-theory` at b17b296 + uncommitted run_bench.py/suites.json changes; `-j1` because a build ran alongside):
```bash
export CBMC_EXP=$HOME/cbmc-bench/exp-bins/x0/cbmc TMPDIR=$HOME/cbmc-bench/tmp-exp
R=experiments/results/x0-invariance
./run_bench.py -c XD,D -p uav_04_washout_block,uav_10_step_modes -t 300 -j 1 -m 2000 -o $R/results.json --markdown $R/results.md --logdir $R/logs
./run_bench.py -c XD,D -p uav_02_math_blocks -t 120 -j 1 -m 2000 -o $R/results.json --markdown $R/results.md --logdir $R/logs --no-goto
```
D is run on today's gotos as a control because cbmc_examples b17b296 moved the X2C sources into `third_party/x2c` after `results.json` was made.

**Result** ([run.out](run.out), [results.json](results.json), `logs/` (not in the repository)):

| proof | config | verdict | wall | CNF before 1st SAT call | dyadic statistics | archived D (`../../../results.json`, `../../../logs/<p>/D.log`) |
|---|---|---|---|---|---|---|
| uav_04_washout_block | XD | ✓ | 0.1 s | 810 / 962 | float=5, pure_dyadic=5, congruence_hits=5, lazy=0 | same CNF, same line |
| | D | ✓ | 0.2 s | 810 / 962 | same | |
| uav_10_step_modes | XD | ✓ | 106 s | 133,304 / 267,798 | float=42, pure_dyadic=42, congruence_hits=0, lazy=0 | same CNF, same line |
| | D | ✓ | 102 s | 133,304 / 267,798 | same | |
| uav_02_math_blocks | XD | TO 120 s | | 18,027 / 62,116; the 4 CNF lines of the first iterations identical | (no line: timeout) | archived D: TO 900 s; its first 4 CNF lines identical |
| | D | TO 120 s | | identical | | |

uav_02 times out under D at 900 s in the archive, so it was given 120 s here and compared on its refinement trajectory (the CNF size after each of the first iterations) instead of the final statistics.

**Gate: pass.** XD reproduces D's CNF sizes and dyadic statistics exactly, on today's gotos and against the archive. The goto move in b17b296 changed nothing observable. All later experiments rerun this check on every new binary snapshot.
