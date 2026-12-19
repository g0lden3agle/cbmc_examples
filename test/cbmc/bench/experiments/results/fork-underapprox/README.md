# The fork with its under-approximation switched on (`--dyadic-underapprox`) (done)

**Question.** Dropping the under-approximation made upstream `--refine-arithmetic` + congruence worse ([../refine-no-underapprox](../refine-no-underapprox/README.md): 7/10 → 6/10, more operations went exact). The fork has it off by default. Does the fork gain from switching it on? Asked by Scott, 2026-12-17.

**What the flag does in the fork** (`~/cbmc` `9cfe6859de`, `refine_arithmetic.cpp`, `initialize()` and `check_UNSAT`): every non-constant operand bit of an approximated operation is assumed zero at first; when an assumption appears in the UNSAT core, the fork relaxes it per operand (only operands in the conflict), rather than upstream's fixed schedule (all zero → fraction zero → free).

**Configs** (binary `~/cbmc-lazy-congruence/build/bin/cbmc`: fork + lazy-congruence patch, MiniSat):
- Du = D + `--dyadic-underapprox` (full method), all 10 proofs.
- Pu = P + `--dyadic-initial-bits 23 --dyadic-underapprox` (point lemmas only), the 8 proofs P was run on.

Reference records D, P, B (from ../x2c-ablation) and Ruc (from ../refine-congruence) copied into results.json. MiniSat, 900 s, `-j2`, `-m 2000`, queued behind ../refine-one-shot-simplifier so that no more than two cbmc runs share the machine.

```
cd ~/cbmc_examples/test/cbmc/bench
D=~/cbmc-dyadic-upstream/results/fork-underapprox
./run_bench.py -c Du -p 'uav_1[0-6]_*,uav_0[2-4]_*' -t 900 -j 2 -m 2000 -o $D/results.json --markdown $D/results.md --logdir $D/logs --no-goto
./run_bench.py -c Pu -p 'uav_02_*,uav_03_*,uav_1[1-6]_*' -t 900 -j 2 -m 2000 -o $D/results.json --markdown $D/results.md --logdir $D/logs --no-goto
```

**X2C bench result** (MiniSat, 900 s, one run per cell, 22:24–23:17; [results.md](results.md), [run.out](run.out), logs in [logs/](logs/)):

| proof | D: full method | Du: + under-approx. | P: points only | Pu: + under-approx. | Ruc: upstream + congruence |
|---|---|---|---|---|---|
| uav_02 math blocks | TO | **✓ 771 s** | ✓ 645 s | **TO** | ✓ 102 s |
| uav_03 PI | ✓ 1 s | ✓ 3 s | ✓ 0 s | ✓ 2 s | ✓ 1 s |
| uav_04 washout | ✓ 0 s | ✓ 0 s | – | – | ✓ 0 s |
| uav_10 step, modes | ✓ 89 s | ✓ 97 s | – | – | ✓ 66 s |
| uav_11 step, filters | ✓ 115 s | ✓ 86 s | ✓ 67 s | ✓ 64 s | ✓ 64 s |
| uav_12 step, rudder | ✓ 76 s | ✓ 96 s | ✓ 66 s | ✓ 66 s | ✓ 64 s |
| uav_13 step, EKF | ✓ 216 s | **TO** | TO | TO | TO |
| uav_14 step, GPS | ✓ 143 s | ✓ 116 s | ✓ 82 s | ✓ 83 s | TO |
| uav_15 step, lateral | ✓ 178 s | ✓ 161 s | ✓ 97 s | **TO** | ✓ 115 s |
| uav_16 step, longitudinal | ✓ 144 s | ✓ 188 s | ✓ 143 s | **TO** | TO |
| **proved** | 9 / 10 | 9 / 10 | 7 / 8 | 4 / 8 | 7 / 10 |

Refinement statistics from the fork's own summary line (`Total iterations`, `Dyadic MRA ops`; D's logs are in the committed benchmark, not here):

| proof | P: iterations / exact fallbacks | Pu | Du |
|---|---|---|---|
| uav_02 math (11 float ops) | 4 / 0 | TO | 16 / 0 |
| uav_14 GPS (94 ops) | 47 / 46 | 79 / 36 | 162 / 7 |
| uav_15 lateral (106 ops) | 90 / 77 | TO | 214 / 22 |
| uav_16 longitudinal (114 ops) | 114 / 103 | TO | 309 / 32 |

## Result

**The fork does not gain from its under-approximation.** With the full method it trades one proof for another (math blocks now proves in 771 s, EKF now times out; the rest within roughly ±30 %); with point lemmas only it loses three of seven (math, lateral, longitudinal).

- This is the opposite of upstream, where dropping the under-approximation made `--refine-arithmetic` + congruence worse ([../refine-no-underapprox](../refine-no-underapprox/README.md)). The two implementations differ: upstream relaxes all operands of an operation on a fixed schedule (all zero → fraction zero → free); the fork relaxes per operand, only for operands in the UNSAT core.
- With under-approximation on, the fork needs many more iterations (GPS 47 → 79 points-only, lateral 90 → 214 full method) and keeps more operations abstract (fewer exact fallbacks).
- **A side observation that matters for the explanation of the GPS/longitudinal gap:** P proves longitudinal while sending 103 of its 114 float operations to the exact circuit, and lateral with 77 of 106. So P's advantage over upstream + congruence on those proofs is not "keeping operations abstract" either: both end up mostly exact, but the fork's SAT calls are much cheaper (P longitudinal: 114 iterations, 76 s of SAT in total; Ruc: 50 solver calls in 900 s). Candidates for that difference, still unmeasured: the trivial-constant bypass, the topological propagation pass, the order and timing of fallbacks, and the exact circuit itself (the fork builds it with the symbolic rounding mode; upstream with the model's constant one).
- Caveat: one run per cell; math blocks at 771 s and EKF at 216 s are close enough to the 900 s limit that solver-trajectory noise could flip them. Repeats needed before anything goes in a paper.
