# `--refine-congruence` prototype on upstream `--refine-arithmetic` (done)

**Question.** Does adding congruence (structural sharing + lazy Ackermannization) to the *existing* `--refine-arithmetic` reproduce what ablation P showed? If so, PR2 can target `--refine-arithmetic` directly.

**Prototype.** `~/cbmc-bench/refine-congruence`, branch `exp/refine-congruence` on upstream `develop` `231236a902`, uncommitted (`git diff` there; 148 added lines in 5 files). Opt-in flag `--refine-congruence`; with the flag off the code path is upstream's.
- Structural sharing in `add_approximation`: key = operator, type, operand literal vectors (sorted for `*`, float `+`, float `*`); on a hit the existing approximation's result is reused.
- Lazy Ackermannization in `check_SAT()`: approximations grouped by (operator, type, operand values incl. the rounding mode); for a pair with different result values, add `(all operands equal) ⇒ (results equal)`, once per pair.
- Statistics line at the end: `Congruence: sharing hits N, lazy lemmas M`.
- Build: `bench-cadical/build` (MiniSat default, CaDiCaL available), 0.7 min with ccache.

**Smoke tests** (`../../tools`-independent, run by hand):

| test | default | `--refine-arithmetic` | `+ --refine-congruence` |
|---|---|---|---|
| `x*y` vs `y*x` bitwise (NaN-aware) | timeout 120 s | timeout | proved 0.03 s |
| same formula, second copy through muxes | timeout | timeout | proved 0.03 s |
| `k*(u+v)` vs `k*u + k*v` (false for floats) | counterexample | counterexample | counterexample |

**Regression differential** ([regression-diff.json](regression-diff.json), `tools/diff_regression.py`): upstream `regression/cbmc` CORE tests in float/arithmetic directories that don't select another solver: 51 tests, all three variants give the expected verdict, no disagreements. Thin; the full suite is still a pre-PR item.

## X2C bench

**Setup.** 2026-12-17, this machine (4 cores, 7.8 GB), MiniSat for every config, 900 s timeout, `-j2`, `-m 2000`, one run per cell (no repeats, so treat differences under ~10 % as noise). 10 proofs: unit proofs uav_02–04, step proofs uav_10–16. Ru and Ruc use the same binary (`bench-cadical/build`, `6.11.0 (231236a902-dirty)`), Ruc only adds the flag. B, D and P are copied from [../x2c-ablation](../x2c-ablation/README.md) (fork `9cfe6859de` with and without the lazy-congruence patch, same base commit).

Command, from `~/cbmc_examples/test/cbmc/bench` ([run.out](run.out), logs in [logs/](logs/), raw [results.json](results.json), table [results.md](results.md)):

```
D=~/cbmc-dyadic-upstream/results/refine-congruence
for c in Ruc Ru; do ./run_bench.py -c $c -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 \
  -o $D/results.json --markdown $D/results.md --logdir $D/logs --no-goto; done
```

| proof | Ru: `--refine-arithmetic` | Ruc: + `--refine-congruence` | P: fork, congruence + point lemmas | D: fork, full method | B: fork, no lazy congruence |
|---|---|---|---|---|---|
| uav_02 math blocks | TO | ✓ 102 s | ✓ 645 s | TO | ✓ 13 s |
| uav_03 PI | TO | ✓ 1 s | ✓ 0 s | ✓ 1 s | TO |
| uav_04 washout | TO | ✓ 0 s | – | ✓ 0 s | ✓ 0 s |
| uav_10 step, modes | ✓ 68 s | ✓ 66 s | – | ✓ 89 s | ✓ 74 s |
| uav_11 step, filters | TO | ✓ 64 s | ✓ 67 s | ✓ 115 s | TO |
| uav_12 step, rudder | TO | ✓ 64 s | ✓ 66 s | ✓ 76 s | TO |
| uav_13 step, EKF | TO | TO | TO | ✓ 216 s | TO |
| uav_14 step, GPS | TO | TO | ✓ 82 s | ✓ 143 s | TO |
| uav_15 step, lateral | TO | ✓ 115 s | ✓ 97 s | ✓ 178 s | TO |
| uav_16 step, longitudinal | TO | TO | ✓ 143 s | ✓ 144 s | TO |
| **proved** | **1 / 10** | **7 / 10** | 7 / 8 run | 9 / 10 | 3 / 10 |

*(Note, 2026-12-19 overnight: the D column (and B, P, copied from ../x2c-ablation) come from runs of the committed benchmark, which ran 3 in parallel (`-j 3`, `-m 2200`), while Ru and Ruc ran `-j2`. Repeated at `-j2` with the same binary, D is 1.4–1.75× faster on 6 of its 7 cells of at least 5 s (EKF 132–134 s, lateral 101–103 s against Ruc 105 s, GPS 82–83 s, longitudinal 84 s): [../repeats](../repeats/README.md). Proof counts are unaffected; time comparisons between D and Ru/Ruc in this table are biased against D.)*

Times are wall time (symbolic execution + solver). The step proofs spend about 63 s before the solver starts (uav_10 has no float work for the solver at all: 0 SAT calls in both Ru and Ruc), so the solver part of e.g. filters is 1 s (Ruc) vs 2 s (P).

Refinement activity, counted from the logs (`grep -c` on the solver messages; TO rows are counts at the moment of the kill):

| proof | Ru SAT / UNSAT calls | Ruc SAT / UNSAT calls | Ruc sharing hits | Ruc lazy lemmas |
|---|---|---|---|---|
| uav_02 math | 13 / 4 (TO) | 3 / 7 | 1 | 4 |
| uav_03 PI | 27 / 2 (TO) | 3 / 3 | 2 | 7 |
| uav_04 washout | 16 / 4 (TO) | 0 / 1 | 5 | 0 |
| uav_11 filters | 51 / 6 (TO) | 3 / 8 | 18 | 15 |
| uav_12 rudder | 18 / 7 (TO) | 4 / 9 | 5 | 26 |
| uav_13 EKF | 38 / 47 (TO) | 20 / 45 (TO) | – | – |
| uav_14 GPS | 56 / 9 (TO) | 37 / 11 (TO) | – | – |
| uav_15 lateral | 41 / 9 (TO) | 29 / 13 | 1 | 106 |
| uav_16 longitudinal | 36 / 7 (TO) | 41 / 9 (TO) | – | – |

(The statistics line is printed only when the solver finishes, so TO runs have no sharing/lemma counts.)

## Result

1. **Congruence alone turns upstream `--refine-arithmetic` from 1/10 to 7/10 on these proofs, and from 0/6 to 3/6 on the non-trivial step proofs.** Ru's only success (uav_10) has no float work for the solver. Where Ruc proves something, it does so in a handful of refinement rounds; Ru keeps finding spurious models until the timeout.
2. **Both mechanisms matter.** The washout proof needs only structural sharing (5 sharing hits, 0 lazy lemmas, solved in the first SAT call), matching B and E in the ablation. Rudder and lateral are carried by lazy lemmas (26 and 106 lemmas, few sharing hits).
3. **Where both prove, Ruc matches P** (filters, rudder, PI within noise; lateral 115 s vs 97 s) **and is much faster on the math-block unit proof** (102 s vs 645 s), probably because upstream goes exact after 5 point lemmas per operation where the fork keeps refining.
4. **Ruc does not close the whole gap:** GPS and longitudinal still time out (P: 82 s and 143 s), and EKF needs the full fork method (D: 216 s). The fork's `--refine-dyadic` differs from upstream `--refine-arithmetic` in more than congruence and interval boxes. Candidates, from reading the fork code (not yet measured):
   - **Under-approximation is off by default** in the fork (`dyadic_underapprox = false`, opt in with `--dyadic-underapprox`). Upstream always starts each float operation with its operand fractions forced to zero and relaxes on UNSAT ("Found assumption … in proof"). The GPS Ruc log ends in that phase; the longitudinal and EKF logs end in a SAT call after several operations had already gone to their exact circuit (state 10000), so the under-approximation is not the whole story.
   - **MiniSat's simplifier runs once** (`set_one_shot_simplifier()` in the fork's `dec_solve`), not before every incremental call.
   - **Trivial constants go straight to the circuit** (`is_trivial_float_const`: ×0, ×±1/power of two, +0, NaN, ∞).
   - **A topological propagation pass** in the fork's `check_SAT` that refines downstream operations in the same round.
   - **Fallback policy:** cost-dependent cap (`compute_effective_max_splits`, default up to 64) vs upstream's fixed 5.

**Consequence for the plan.** PR2 (congruence on `--refine-arithmetic`) stands on its own: opt-in flag, ~150 lines, a large measured gain, no disagreements in the regression differential. The GPS/longitudinal gap is a separate question; the next step is to ablate the candidates above one at a time on the prototype (under-approximation first) to see which of them belong in PR1 ("fixes to `--refine-arithmetic`") or need their own PR.
