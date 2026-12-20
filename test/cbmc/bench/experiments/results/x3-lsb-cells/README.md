# X3: LSB-exact cells for integer multiplication (`--dyadic-lsb-cells`)

**Question** (plan X3; survey §4.5 2-adic causality, H16, CS5 blinky). Integer `*` mod 2^w has an exact 2-adic "cell": the low k bits of the product depend only on the low k bits of the operands. If the dyadic refinement adds those slices (k = 4, 8, 16, …) instead of walking interval cells, does it need fewer cells and fewer fallbacks to the full multiplier circuit on blinky, with no regression on the micro-tests?

**Branch / commit.** `~/cbmc-exp`, `exp/basis-03-lsb-cells` 0f1d9a43ee (on X6 → X1 → b9dcf50190 = D). New `src/solvers/refinement/dyadic_lsb.{h,cpp}`; hooks in `refine_arithmetic.cpp` (+28/−4), `bv_refinement.h`, `bv_refinement_loop.cpp`, `solver_factory`. Binary `~/cbmc-bench/exp-bins/x3/cbmc`. k schedule: on a spurious product whose lowest differing bit d < w/2, add the k-bit slice, k = max(4, next pow2 ≥ d+1); a repeat hit doubles k; k = w is the existing exact circuit (counted as `circuit_fallback` and `exact`).

**Soundness checks (passed before any benchmark, re-run by the orchestrator on the snapshot).** Unit `[dyadic_lsb]` 4 cases / 2,631,630 assertions (exhaustive w ≤ 8 slice correctness + random 32/64-bit); `basis_experiments` all pass incl. `lsb_mutant` FAIL; `regression/cbmc/dyadic_refinement` 36/36 with and without the flag. **Flag-off invariance:** XD on the x3 binary gives the same CNF, iteration and `Dyadic MRA ops` lines as x0/D on uav_04 (810/962) and uav_10 (133,304/267,798); uav_02 times out as D ([invariance.md](invariance.md)).

**Commands.** `bench/theory/x3_queue.sh` (`CBMC_EXP=~/cbmc-bench/exp-bins/x3/cbmc`, TMPDIR on disk, 2000 MB): micro-tests `theory/run_micro.py -d ~/cbmc-bench/exp-bins/x3-tests/basis_experiments -c XD,XD-lsb,Bzb -t 120 -j 1`; blinky `run_bench.py -c XD,XD-lsb -p blinky_04_led_inductive,blinky_05_master_inductive -t 300 -j 1`; FOC `run_bench.py --foc-real-arith -c XD-lsb -p <theory-foc9> -t 300 -j 2`. Log: [run.out](run.out). 2026-12-19 16:2x–17:25.

## Micro-tests (120 s; [micro/results.md](micro/results.md))

| test | expect | Bzb | XD | XD-lsb |
|---|---|---|---|---|
| int_q15_mult_lsb | ✓ | ✓ 3.9 s | ✓ 0.1 s | ✓ 0.1 s |
| lsb_identity | ✓ | ✓ 0.1 s | ✓ 0.3 s | ✓ 0.2 s |
| parity_product | ✓ | ✓ 0.1 s | ✓ 0.1 s | ✓ 0.1 s |
| lsb_mutant (soundness control) | ✗ | ✗* | ✗ 0.1 s | ✗ 0.1 s |

\* Bzb `ERROR` = Boolector-mode `sat` that CBMC cannot parse, i.e. the expected counterexample. No regression, but also no headroom: D already decides these in ≤ 0.3 s. (The subagent's iteration counts: lsb_identity 2 LSB lemmas vs 26 cells + 2 fallbacks; int_q15 3 iterations vs 18.)

## blinky (300 s; [blinky.md](blinky.md), [blinky-logs/](blinky-logs/))

| proof | config | result | refinement iterations | dyadic cells | LSB lemmas (max k) | exact-circuit fallbacks | final CNF vars / clauses |
|---|---|---|---|---|---|---|---|
| blinky_04_led_inductive | XD | ✓ 0 s | 15 | 13 | – | 1 | 9,703 / 15,401 |
| | XD-lsb | ✓ 1 s | **5** | 0 | 4 (32) | **1** | 9,213 / 15,615 |
| blinky_05_master_inductive | XD | ✓ 1 s | 18 | 16 | – | 1 | 15,487 / 22,273 |
| | XD-lsb | ✓ 1 s | **5** | 0 | 4 (32) | **1** | 14,789 / 22,071 |

Archived baseline (plan): 17 cells and 1 fallback. The LSB slices replace the interval walk (13–16 cells → 4 lemmas, iterations 3× fewer) but the walk still ends at k = 32 = the exact multiplier: the inductive step needs all 32 bits of `counter * step` (the wrap test compares full words), which no 2-adic truncation can avoid. Wall time is under 1 s either way.

## theory-foc9, real arithmetic (300 s, -j2; [foc9-real.md](foc9-real.md))

| proof | XD (x1 run, [../x1-polynorm](../x1-polynorm/README.md)) | XD-lsb |
|---|---|---|
| foc_10f_step_park | ✓ 3 s: 22 cells, **0 fallbacks**, 5 iterations | ✓ **37 s**: 8 cells, 24 LSB lemmas (max k 64), **8 exact fallbacks**, 6 iterations |
| other 8 (04, 10, 10b, 10d, 11, 11a, 12c, 14) | TO | TO |

On Park the LSB schedule escalates the eight 64-bit Q31 products to the exact circuit, where D's interval cells settle them without any circuit; that turns a 3 s proof into 37 s (> 2×, a real regression in a single run). The FOC failures are about high bits (Q31 results are `>> 31`), the opposite end from what the slice abstracts.

## Gate: **fail — do not pursue.**
Success needed fewer cells *and* fewer fallbacks on blinky with no regression. Fallbacks are unchanged (1 → 1), the gain is only refinement iterations at sub-second scale, and the one FOC proof D closes gets 12× slower with 8 new exact circuits.

## For the survey
2-adic causality is real and cheap to exploit (exact low-bit slices are sound and need a few lemmas where interval cells need a dozen), but on this corpus it is the wrong end of the word: the blinky inductive step needs the whole product, and the fixed-point FOC arithmetic consumes the *high* half after `>> 31`. Treat H16 (two-ended towers, LSB side) as **tested, negative on this suite**; a useful variant would be an MSB-side (Q-format) cell, which is what D's interval cells already approximate.
