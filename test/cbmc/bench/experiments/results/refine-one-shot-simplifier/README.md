# Upstream `--refine-arithmetic` + congruence, with MiniSat's preprocessor run once (done)

**Question.** Second fork default from the list in [../refine-congruence](../refine-congruence/README.md) (the first, dropping the under-approximation, made things worse: [../refine-no-underapprox](../refine-no-underapprox/README.md)). Upstream's refinement loop uses MiniSat's `SimpSolver` and lets it run its preprocessor (variable elimination, subsumption) before **every** incremental call. The fork calls `prop.set_one_shot_simplifier()` in `dec_solve`, which passes `turn_off_simp = true` to `SimpSolver::solve`: the preprocessor runs before the first call and is then switched off. Does that close the GPS / longitudinal gap?

**Change.** Port of the fork's change (`prop.h`, `satcheck_minisat2.{h,cpp}`, about 20 lines) into the prototype, behind a new experiment-only flag `--refine-one-shot-simplifier`; the under-approximation stays on (upstream default). Snapshot: [../../patches/refine-congruence-prototype-v3.patch](../../patches/refine-congruence-prototype-v3.patch) (199 lines over upstream `develop` `231236a902`, all three prototype flags). Without the flag the solver call is the same as upstream's (`solve(assumptions, true, false)` are MiniSat's defaults). The binary was rebuilt for this, so Ru/Ruc/Rucn were measured on an earlier build of the same tree; their code paths are unchanged.

**Soundness checks.**
- Regression differential ([regression-diff.json](regression-diff.json)): 51 CORE float/arithmetic tests; default, R + congruence, R + one-shot, R + congruence + one-shot: all 51 as expected in every variant, no disagreements.
- Rounding-mode bug repro: still wrong with the flag, as expected (unrelated).

**X2C bench.** Config Rucs = `--refine-arithmetic --refine-congruence --refine-one-shot-simplifier`, MiniSat, 900 s, `-j2`, `-m 2000`, 10 proofs; reference records Ruc, Rucn, P, D copied from the earlier folders. Started 2026-12-17 21:51.

```
cd ~/cbmc_examples/test/cbmc/bench
D=~/cbmc-dyadic-upstream/results/refine-one-shot-simplifier
./run_bench.py -c Rucs -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 \
  -o $D/results.json --markdown $D/results.md --logdir $D/logs --no-goto
```

**X2C bench result** (MiniSat, 900 s, one run per cell; [results.md](results.md), [run.out](run.out), logs in [logs/](logs/)):

| proof | Ruc: congruence | Rucs: congruence, one-shot simplifier | Rucn: congruence, no under-approx. | P: fork, points only |
|---|---|---|---|---|
| uav_02 math blocks | ✓ 102 s | ✓ 178 s | ✓ 453 s | ✓ 645 s |
| uav_03 PI | ✓ 1 s | ✓ 1 s | ✓ 0 s | ✓ 0 s |
| uav_04 washout | ✓ 0 s | ✓ 0 s | ✓ 0 s | – |
| uav_10 step, modes | ✓ 66 s | ✓ 65 s | ✓ 65 s | – |
| uav_11 step, filters | ✓ 64 s | ✓ 65 s | ✓ 65 s | ✓ 67 s |
| uav_12 step, rudder | ✓ 64 s | ✓ 64 s | ✓ 64 s | ✓ 66 s |
| uav_13 step, EKF | TO | TO | TO | TO |
| uav_14 step, GPS | TO | TO | TO | ✓ 82 s |
| uav_15 step, lateral | ✓ 115 s | ✓ 475 s | TO | ✓ 97 s |
| uav_16 step, longitudinal | TO | TO | TO | ✓ 143 s |
| **proved** | 7 / 10 | 7 / 10 | 6 / 10 | 7 / 8 run |

Refinement activity (log counts; TO rows at the kill):

| proof | SAT / UNSAT calls, Ruc → Rucs | spurious models | went exact |
|---|---|---|---|
| uav_02 math | 3/7 → 4/8 | 29 → 41 | 0 → 0 |
| uav_13 EKF (TO) | 20/45 → 26/46 | 1313 → 1554 | 155 → 163 |
| uav_14 GPS (TO) | 37/11 → 41/9 | 417 → 402 | 52 → 55 |
| uav_15 lateral | 29/13 → 29/15 | 571 → 575 | 80 → 81 |
| uav_16 longitudinal (TO) | 41/9 → 34/10 | 520 → 598 | 70 → 89 |

## Result

**Negative: running MiniSat's preprocessor only once does not close the gap and makes upstream + congruence slower.** Same 7 proofs as Ruc; lateral 115 s → 475 s and math blocks 102 s → 178 s; GPS, longitudinal, EKF still time out.

- The refinement trajectory is nearly the same (lateral: 29 SAT calls in both, 571 vs 575 spurious models, 80 vs 81 operations exact), so the difference is the cost per SAT call: re-running variable elimination and subsumption on each round's new lemmas and circuits pays off on these instances.
- For PR planning: nothing for PR1; keep upstream's per-call simplification.
- Two of the five candidate fork defaults are now ruled out (under-approximation off, one-shot simplifier); both made upstream + congruence worse. Remaining: trivial-constant bypass, topological propagation pass, fallback cap. Note that the fork has both of the tested defaults switched the "worse" way and still proves GPS and longitudinal, so its advantage there must be large; [../fork-underapprox](../fork-underapprox/README.md) checks whether the fork itself gains from the under-approximation.
