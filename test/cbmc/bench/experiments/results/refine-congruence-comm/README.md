# L2: crosswise congruence and integer point lemmas on the `--refine-congruence` prototype (2026-12-20)

Task 2 of [doc/handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md](../../../../../../doc/handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md). This experiment ports X1b ([x1b-lazy-commutative](../x1b-lazy-commutative/README.md)) from the dyadic fork to the upstream-based `--refine-congruence` prototype. It also delays exact integer multipliers until after point lemmas.

**Answer: yes.** With both changes (configuration `Rucci`), the prototype proves the real-arithmetic Park, inverse Park and voltage-limit cones in 2–7 s. Without them the prototype times out: at 300 s here, and on Park even at 3600 s on the Ryzen (`Ruc-cad`; there `Ax-cad` needed 2482 s). The crosswise lemma alone (`Rucc`) is not enough on FOC. The integer point lemmas are what let the congruence lemmas act at all, because without them every 64-bit Q31 product is bit-blasted in the first iteration.

## Binary

Branch `paper/refine-congruence` of meowFlute/cbmc, to be tagged `paper-v1/refine-congruence`. It sits on top of 68f283592e (prototype v6 plus the `--share-float-ops` regression tests). Every new flag is off by default.

| Commit | Flag | What it does |
|---|---|---|
| 73ac5493ac | `--share-commutative` | Puts v6's commutative operand sorting in the sharing cache behind a flag, so that `--share-float-ops` alone is v5 again. |
| f28a426c44 | `--refine-congruence-comm` | Keys eligible operations by their sorted operand values: integer `*`, and float `+` and `*` with a constant valid rounding mode. Pairs whose operands are swapped get the lemma `a.op0 = b.op1 ∧ a.op1 = b.op0 [∧ rm] ⇒ a.res = b.res`. |
| 9572b3473e | `--refine-int-point` | Integer `*`, `/` and `%`: up to `--max-node-refinement` point lemmas `op0 = c0 ∧ op1 = c1 ⇒ res = c` before the exact circuit. Upstream builds the circuit in the first iteration. |
| 69a730c5c0 | `--refine-trivial-bypass` | Task 3; see [refine-gap-ablation](../refine-gap-ablation/README.md). |
| f34cf82a77 | `--refine-topo-taint` | Task 3; see [refine-gap-ablation](../refine-gap-ablation/README.md). |

The measured binary is a snapshot of f34cf82a77 built with `sat_impl="minisat2;cadical"`: `~/cbmc-bench/exp-bins/refcong-v7/cbmc`. The queue script is [../../../theory/l2l3_queue.sh](../../../theory/l2l3_queue.sh) and its output is [../refine-gap-ablation-queue.out](../refine-gap-ablation-queue.out). Every run used at most 2 cbmc processes at a time, with 2000 MB each, on the 2-core / 7.7 GB machine.

New configurations in `run_bench.py`:

| Configuration | Flags |
|---|---|
| `Rucc`, `Rucc-cad` | `--refine-arithmetic --refine-congruence --refine-congruence-comm` |
| `Rucci`, `Rucci-cad` | the same plus `--refine-int-point` |

## Flag-off invariance

`Ruc` and `Ruc-cad` ran on uav_04 and uav_10 with the v7 binary and with the reference prototype build, a `231236a902-dirty` binary whose `--refine-*` code is the same as v5's. The CNF size lines and the iteration lines in the logs are identical, for example uav_10 `Ruc` at 130,403 variables and 105,224 clauses. Data: [invariance-v7.md](invariance-v7.md), [invariance-ref.md](invariance-ref.md).

## Micro-tests (X1b's, 120 s)

Data: [micro/results.md](micro/results.md).

| Test | Ruc | Rucc | Rucci |
|---|---|---|---|
| lazy_comm_float | TO | ✓ 0.1 s | ✓ 0.1 s |
| lazy_comm_int | TO | TO | ✓ 0.1 s |
| lazy_comm_q31 | TO | TO | ✓ 0.1 s |
| lazy_comm_float_mutant | ✗ 0.3 s | ✗ 0.2 s | ✗ 0.2 s |
| lazy_comm_int_mutant | ✗ 0.1 s | ✗ 0.1 s | ✗ 0.1 s |

The plan's diagnosis is confirmed. Under `Rucc`, the crosswise lemma is emitted in the same `check_SAT` call in which upstream already bit-blasts the full integer multiplier. So integer and Q31 identities need `--refine-int-point`.

## The 6 hard real-arithmetic FOC cones (`--foc-real-arith`, 300 s)

Data: [foc6-real.md](foc6-real.md).

| Proof | Rucc-cad | Rucci-cad | Rucci (MiniSat) | Lemmas (Rucci-cad) |
|---|---|---|---|---|
| foc_04_filters | TO | TO | | |
| foc_10d_step_clarke | TO | TO | | |
| foc_10f_step_park | TO | **✓ 5 s** | **✓ 3 s** | sharing 4, lazy 12, crosswise 0 |
| foc_11a_step_invpark | TO | **✓ 3 s** | **✓ 2 s** | sharing 4, lazy 6, crosswise 3 |
| foc_12c_step_qloop | TO | TO | | |
| foc_14_step_vlim | TO | **✓ 22 s** | **✓ 7 s** | sharing 6, lazy 8, crosswise 1 |

For comparison:

- **Fork with X1b** (`XD-comm`, 300 s): Park 2 s, inverse Park 2 s, vlim 4 s; the other three cones time out. That is the same set of proofs.
- **Ryzen run, 3600 s / 8 GB** (`runs/Ryzen-…-20261219-1411`):
  - Park: `Ruc-cad` TIMEOUT, `Bzb` TIMEOUT, `Ax-cad` ✓ 2482 s.
  - Clarke: `Ruc-cad` ✓ 1887 s, `Bzb` ✓ 789 s, `Ax-cad` ✓ 2545 s.
  - Filters: `Ax-cad` ✓ 1158 s, `Bzb` ✓ 1838 s, `Ruc-cad` TIMEOUT.
  - Qloop: only `Bzb` ✓ 384 s.
- **Park:** it needs no crosswise lemma. Congruence plus delayed integer multipliers is enough.

## Non-vacuity: FOC operand mutants (`Rucci-cad`)

These are the same mutants as in X1b ([mutants/](mutants/)):

| Mutant | Expected | Verdict | Crosswise lemmas |
|---|---|---|---|
| invpark_beta_cos_to_sin | FAIL | **FAIL** 6.6 s | 3 |
| invpark_beta_d_to_q | FAIL | **FAIL** 7.6 s | 2 |
| invpark_commuted_ok (`sin·d` → `d·sin`) | PASS | PASS 2.3 s | 1 |
| vlim_q_to_d | FAIL | **FAIL** 27.7 s | 1 |
| vlim_hypot_dd | FAIL | **FAIL** | 0 |
| vlim_commuted_ok | PASS | PASS 14.5 s | 0 |

## UAV smoke

`Rucc-cad` and `Rucci-cad` prove uav_04 in 0 s and uav_10 in 64–65 s, the same as `Ruc-cad` ([smoke.md](smoke.md)).

## Conclusions

1. **The crosswise lemma and delayed integer circuits go together.** Measured on the upstream-based prototype, they reproduce X1b's FOC result.
2. **Default under `--refine-congruence`.** For PR2 (`cand/upstream-superset` C1), the crosswise lemma is built into `--refine-congruence`; it costs nothing when there are no swapped pairs.
3. **`--refine-int-point` in the headline configuration.** It is commit C2. It is part of `S-refine` because no measured case got worse. It stays a separate switch, because it changes integer refinement even without congruence.
4. **What stays unproved.** Filters, Clarke and qloop remain at 300 s under every configuration on this machine. This agrees with X5 and the K-hit listing, which point at the `INT32_MIN` fix-ups and the PI integrator state rather than at algebra.

## Ryzen 7 5800X (`runs/paper-v1`, 2026-12-21) and a correction

The paper-v1 run repeated these cells on the second machine at 900 s, and on the 6 hard cones at 3600 s:

| Real-arithmetic FOC cones | Rucc-cad | Rucci-cad | XD-comm-cad (for comparison) |
|---|---|---|---|
| all 20 at 900 s | 14/20 | **18/20** | 20/20 |
| Park / inverse Park / vlim | TO / TO / TO | ✓ 2 / ✓ 1 / ✓ 12 s | ✓ 2 / ✓ 1 / ✓ 3 s |
| qloop at 900 s / 3600 s | ✓ 279 s / – | ✓ 265 s / ✓ 199 s | ✓ 94 s / ✓ 83 s |
| Clarke at 3600 s | – | ✓ 1754 s | ✓ 322 s |
| filters at 3600 s | – | TO | ✓ 261 s |

- **Two of the conclusions above hold.** Crosswise congruence needs integer point lemmas: without int-point, the cones built on integer `q31_mul` fail. Rucci-cad is faster than XD-comm-cad on several cones, for example duty at 78 s against 235 s.
- **Conclusion 4 was too pessimistic.** qloop and Clarke are provable with classic refinement when there is more time. Filters is still never proved.
- **Correction to conclusion 2.** Crosswise congruence is not free. With it, classic refinement no longer proves `uav_13_step_ekf`: Ruc-gap-cad proves it in 119 s on the Ryzen, while the same flags plus crosswise time out, both in the prototype and in the superset ([EKF check](../upstream-superset/README.md#follow-up-2026-12-22-why-s-refine-cad-does-not-prove-ekf)). For upstream, crosswise should be its own opt-in flag rather than built into `--refine-congruence`.
