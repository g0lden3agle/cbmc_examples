# Upstream `--refine-arithmetic` + congruence, without the initial under-approximation (done)

**Question.** With congruence, upstream `--refine-arithmetic` proves 7 of 10 X2C proofs ([../refine-congruence](../refine-congruence/README.md)); GPS and longitudinal still time out, though the fork's point-lemma ablation P proves them. The fork differs from upstream in several loop defaults. This experiment tests the first one: the fork does **not** start with an under-approximation (`dyadic_underapprox = false`), while upstream forces every approximated operation's operands to zero at first and relaxes on UNSAT (operands zero → fraction zero → free).

**Change.** New experiment-only flag `--refine-no-underapprox` in the prototype (`~/cbmc-bench/refine-congruence`, uncommitted; [../../patches/refine-congruence-prototype-v2.patch](../../patches/refine-congruence-prototype-v2.patch), 161 lines in total over upstream `develop` `231236a902`): `initialize()` returns before adding the under-approximation assumptions, exactly as the fork does when `dyadic_underapprox` is off. With the flag off the code path is unchanged.

**Soundness checks.**
- Regression differential ([regression-diff.json](regression-diff.json)): the same 51 CORE float/arithmetic tests as before, variants default, R, R + no-underapprox, R + congruence + no-underapprox: all as expected, no disagreements.
- The rounding-mode bug repro ([../refine-arith-rounding-bug](../refine-arith-rounding-bug/README.md)) still answers wrongly with the new flag, as expected: the bug is in the over-approximation, not the under-approximation.

**X2C bench.** Config Rucn = `--refine-arithmetic --refine-congruence --refine-no-underapprox`, same binary as Ru/Ruc (rebuilt with the flag), MiniSat, 900 s, `-j2`, `-m 2000`, 10 proofs. Reference records Ru, Ruc, P, D copied from ../refine-congruence. Started 2026-12-17 21:09.

```
cd ~/cbmc_examples/test/cbmc/bench
D=~/cbmc-dyadic-upstream/results/refine-no-underapprox
./run_bench.py -c Rucn -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 \
  -o $D/results.json --markdown $D/results.md --logdir $D/logs --no-goto
```

**X2C bench result** (MiniSat, 900 s, one run per cell; [results.md](results.md), [run.out](run.out), logs in [logs/](logs/)):

| proof | Ruc: congruence | Rucn: congruence, no under-approximation | P: fork, congruence + point lemmas |
|---|---|---|---|
| uav_02 math blocks | ✓ 102 s | ✓ 453 s | ✓ 645 s |
| uav_03 PI | ✓ 1 s | ✓ 0 s | ✓ 0 s |
| uav_04 washout | ✓ 0 s | ✓ 0 s | – |
| uav_10 step, modes | ✓ 66 s | ✓ 65 s | – |
| uav_11 step, filters | ✓ 64 s | ✓ 65 s | ✓ 67 s |
| uav_12 step, rudder | ✓ 64 s | ✓ 64 s | ✓ 66 s |
| uav_13 step, EKF | TO | TO | TO |
| uav_14 step, GPS | TO | TO | ✓ 82 s |
| uav_15 step, lateral | ✓ 115 s | **TO** | ✓ 97 s |
| uav_16 step, longitudinal | TO | TO | ✓ 143 s |
| **proved** | 7 / 10 | 6 / 10 | 7 / 8 run |

Refinement activity from the logs. "Exact" counts operations that went to their exact circuit (the `(state 10000)` messages, after 5 point lemmas); TO rows are counts at the kill.

| proof | SAT / UNSAT calls, Ruc → Rucn | spurious models, Ruc → Rucn | exact, Ruc → Rucn |
|---|---|---|---|
| uav_02 math | 3/7 → 4/1 | 29 → 44 | 0 → 0 |
| uav_11 filters | 3/8 → 2/1 | 15 → 45 | 0 → 0 |
| uav_12 rudder | 4/9 → 4/1 | 31 → 65 | 0 → 0 |
| uav_13 EKF (TO) | 20/45 → 12/0 | 1313 → 2090 | 155 → 313 |
| uav_14 GPS (TO) | 37/11 → 20/0 | 417 → 521 | 52 → 78 |
| uav_15 lateral | 29/13 → 9/0 (TO) | 571 → 632 | 80 → 88 |
| uav_16 longitudinal (TO) | 41/9 → 11/0 | 520 → 654 | 70 → 86 |

## Result

**Negative: the under-approximation is not what separates upstream + congruence from the fork. Turning it off makes upstream + congruence worse** (lateral 115 s → timeout, math blocks 102 s → 453 s; GPS, longitudinal, EKF still time out).

- Without it, the solver returns more spurious models per proof (filters 15 → 45, rudder 31 → 65), more operations exhaust their 5 point lemmas and go exact (EKF 155 → 313), and the timed-out runs complete fewer SAT calls in 900 s (EKF 20 → 12, longitudinal 41 → 11). The later SAT calls are bigger and slower.
- A plausible reading (not tested): forcing operands to zero, then to zero fractions, steers early models toward simple values that the two sides of the miter share, so point lemmas and lazy congruence lemmas fire on the same values for both copies. Free operands give each copy its own values, so the point lemmas don't transfer and each operation burns through its budget.
- So for PR planning: keep upstream's under-approximation; nothing for PR1 here. The fork turns it off by default and still proves GPS/longitudinal, so its advantage there comes from the other candidates (one-shot simplifier, trivial-constant bypass, topological propagation, fallback cap). It may also be worth checking later whether the fork itself gains from `--dyadic-underapprox`.
