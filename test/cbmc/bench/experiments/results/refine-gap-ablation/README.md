# L3: the three remaining D-vs-Ruc gap mechanisms on the UAV suite (2026-12-20/21)

This is Task 3 of [doc/handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md](../../../../../../doc/handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md).

**The gap.** Of the 10 hard UAV proofs, `Ruc` / `Ruc-cad` (upstream develop + `--refine-congruence`) prove 7. D (fork + lazy congruence) proves 9. The three proofs D gets and Ruc misses are uav_13 EKF, uav_14 GPS and uav_16 longitudinal.

**Already ruled out:** two of the fork's defaults, no under-approximation ([refine-no-underapprox](../refine-no-underapprox/)) and the one-shot simplifier ([refine-one-shot-simplifier](../refine-one-shot-simplifier/)).

**Tested here:** the other three mechanisms, each as an opt-in flag on the prototype:

| Mechanism | Flag | What it does |
|---|---|---|
| Point-lemma cap | `--max-node-refinement 24` | Upstream option. Raises the point-lemma limit from 5 to 24 per operation before the exact circuit. |
| Trivial bypass | `--refine-trivial-bypass` | Commit 69a730c5c0. Float operations with a trivial constant operand (0, 1, and for `*` and `/` a power of two) are not abstracted. This is the condition the fork uses. |
| Topo taint | `--refine-topo-taint` | Commit f34cf82a77. In one pass, skip approximations whose operands come from an approximation refined earlier in the same pass. |

**Answer: closes the gap, but no single setting does it.** Each of the three proofs is closed by a different combination, and only with CaDiCaL:

- EKF needs all three mechanisms.
- GPS needs trivial bypass plus topo taint.
- Longitudinal needs m24 plus topo taint, and is lost again when trivial bypass is added.

So over the set of configurations, the prototype proves 10/10. That is one more than D, which proves EKF with MiniSat but not with CaDiCaL. No single configuration proves more than 9 of the 10. So the dyadic interval cells (PR3) are **not required** for these three proofs. The fork's loop heuristics recover them, but they interact in ways that depend on the instance.

## Binary and runs

- **Binary:** `~/cbmc-bench/exp-bins/refcong-v7/cbmc` (branch `paper/refine-congruence`, f34cf82a77, `sat_impl="minisat2;cadical"`). Every flag is off by default. The flag-off invariance is shown in [../refine-congruence-comm/README.md](../refine-congruence-comm/README.md).
- **Limits:** 900 s, 2000 MB, 2 runs at a time, on the 2-core / 7.7 GB machine.
- **Scripts:** [../../../theory/l2l3_queue.sh](../../../theory/l2l3_queue.sh) for the first pass and [../../../theory/l3b_queue.sh](../../../theory/l3b_queue.sh) for the pairs and the EKF mutant.
- **Output:** [../refine-gap-ablation-queue.out](../refine-gap-ablation-queue.out) and [l3b-queue.out](l3b-queue.out).

| proof | Ruc-cad (reference) | m24 | tb | tt | m24+tb | m24+tt | tb+tt | **all three** (Ruc-gap-cad) | all three, MiniSat (Ruc-gap) | D (reference, MiniSat) |
|---|---|---|---|---|---|---|---|---|---|---|
| uav_13_step_ekf | TO | TO | TO | TO | TO | TO | TO | **✓ 216 s; repeat ✓ 214 s** | TO | ✓ 216 s |
| uav_14_step_gps | TO | TO | TO | TO | TO | TO | **✓ 104 s** | **✓ 104 s; repeat ✓ 102 s** | TO | ✓ 143 s |
| uav_16_step_longitudinal | TO | TO | TO | TO | TO | **✓ 76 s** | TO | TO; repeat TO | TO | ✓ 144 s |

- The single-flag runs and the "all three" column are in [results.md](results.md); the pairs and the repeat are in [pairs.md](pairs.md).
- All single-flag and pair columns, and the MiniSat column, are `-cad` configurations except where marked.
- The references come from [../ruc-cadical/](../ruc-cadical/README.md) and [../refine-congruence/](../refine-congruence/README.md).
- In the Ruc-gap-cad EKF proof there were 109 refinement iterations, 19 structural sharing hits and 1242 lazy congruence lemmas.

## Soundness controls

| Control | Configuration | Result |
|---|---|---|
| uav_04 washout regrouping mutant | Ruc-gap-cad | **FAILED** in 1.4 s, as expected ([washout_mutant.out](washout_mutant.out)) |
| uav_04 and uav_10 smoke | Ruc-gap, Ruc-gap-cad | ✓ 0 s and ✓ 64–65 s, the same as Ruc ([smoke.md](smoke.md)) |
| EKF mutant `pred = m->h` (drops the x-axis `C2·(θ−θ⁻)` term) | Ruc-gap-cad | **no verdict in 900 s** (rc 124; [ekf_mutant.out](ekf_mutant.out)) |

The EKF mutant has no verdict under every configuration tried so far:

- D at 20 min;
- XD-class at 900 s ([../x4-class-lemmas/README.md](../x4-class-lemmas/README.md));
- the fuzzer, which misses it because it only matters at −0 and Inf.

So for EKF, non-vacuity rests on the other UAV mutants and on the harness design, not on this mutant. This is an open item.

## Conclusions

1. **What closes the gap.** The three proofs are closed by the fork's loop heuristics: trivial-operation bypass, topological refinement order, and a higher point-lemma cap, used together and with CaDiCaL. The interval lemmas are not what closes them. This agrees with the earlier E/P ablation: congruence plus keeping operations abstract carries the equivalence proofs.
2. **The combinations interact.** EKF needs all three mechanisms, and longitudinal is lost when trivial bypass is added to m24 plus topo taint. No single default proves all 10. For the PR series, C3 (`--refine-trivial-bypass`) and C4 (`--refine-topo-taint`) therefore stay **opt-in** switches. The headline `S-refine` configuration uses Ruc-gap's flags plus Task 2's `--refine-int-point`: it proves the most here, 2 of the 3 gap proofs.
3. **Variance.** Single runs on a 2-core machine. The Ruc-gap-cad repeat agrees within 2 s, but SAT-solver luck could still decide close cells; the Ryzen `paper-ryzen-final` suite reruns all of these.

## Ryzen 7 5800X (`runs/paper-v1`, 2026-12-21)

On the 10 hard UAV proofs at 900 s:

| Configuration | EKF | GPS | Lateral | Longitudinal | Proved |
|---|---|---|---|---|---|
| Ruc-gap-cad | ✓ 119 s | ✓ 57 s | ✓ 99 s | TO | 9/10 |
| Ruc-gap (MiniSat) | TO | ✓ 550 s | ✓ 62 s | TO | 8/10 |
| Ruc-m24-cad | TO | TO | ✓ 60 s | TO | 7/10 |
| Rucc-cad (crosswise, no gap flags) | TO | TO | TO | TO | 6/10 |

The 2-core results hold. All three gap flags together with CaDiCaL close EKF and GPS, longitudinal stays open, and m24 alone does not help. One cell differs: Ruc-gap with MiniSat proves GPS here (550 s), where the 2-core machine proved none.

A later check found that adding `--refine-int-point` keeps EKF (181 s), but adding crosswise congruence loses it ([EKF check](../upstream-superset/README.md#follow-up-2026-12-22-why-s-refine-cad-does-not-prove-ekf)).
