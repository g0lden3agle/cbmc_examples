# Validation of `cand/upstream-superset` (tag `paper-v1/upstream-superset`)

Done 2026-12-21. This branch of meowFlute/cbmc is upstream develop `a48c7a531c` plus every fix and feature planned for upstream, as 16 commits. Its tip is **`cec8aa5998`**, pinned as `SUPERSET_REV` in [build_variants.sh](../../../build_variants.sh). The point of the branch is to test all the planned PRs together before any of them is opened. Nothing has been filed on diffblue/cbmc. Each commit keeps its feature behind an opt-in flag, so the default command is upstream's except for the bug fixes.

## The stack

| # | Commit | What | Flag |
|---|---|---|---|
| A1 | `35d12df5be` | `ROUND_TO_AWAY` overflows to infinity, not to the largest finite value (`float_utilst`, `float_bvt`); [draft issue 01](../../../../../../doc/upstream-drafts/issue-01-round-to-away-overflow/ISSUE.md) | always on |
| A2 | `3b3588d9cb` | `ieee_floatt::operator/=` normalizes subnormal dividends and keeps the sticky bit; [draft issue 04](../../../../../../doc/upstream-drafts/issue-04-ieee-float-div-subnormal/ISSUE.md) | always on |
| A3 | `ad02042989` | `run()` reports a child killed by a signal (exit 128+sig) instead of 0; [draft issue 03](../../../../../../doc/upstream-drafts/issue-03-smt2-solver-signal-crash/ISSUE.md) | always on |
| A4 | `476a989b3b` | SMT2 with FPA: float members of structs | always on |
| A5 | `6777091ba1` | `--refine-arithmetic` with a symbolic rounding mode: point lemmas are guarded by the mode, and an invalid mode gets the exact circuit; [draft issue 05](../../../../../../doc/upstream-drafts/issue-05-refine-arith-symbolic-rm/ISSUE.md) | always on |
| B1 | `0bd6c30871` | share float, typecast and integer circuits with identical operand literals | `--share-float-ops` |
| B2 | `acdd1d7d20` | share commuted operands of commutative operations (unit test `[fmul_symmetry]`: the binary16 `mul` circuit is symmetric) | `--share-commutative` |
| C1 | `1fbe3f8bdb` | congruence lemmas between refined operations, including crosswise (commuted) pairs | `--refine-congruence` |
| C2 | `76fdaa0f25` | point lemmas for integer multiplication/division instead of immediate full circuits | `--refine-int-point` |
| C3 | `aeb63d5ec4` | trivial operands (0, ±1, powers of two) bypass refinement | `--refine-trivial-bypass` |
| C4 | `6be60276f7` | refine in topological order of the formula | `--refine-topo-taint` |
| D1 | `d9923d67a8` | dyadic multi-resolution refinement | `--refine-dyadic` |
| D2 | `35d2f94d30` | `<math.h>` calls lowered to uninterpreted functions with interval axioms | with `--refine-dyadic` |
| D3 | `d6d8ff080e` | witness-driven (lazy) congruence, crosswise included | with `--refine-dyadic`; off with `--no-dyadic-lazy-congruence`, `--no-dyadic-lazy-commutative` |
| D4 | `4d835382f9` | no shared result for an operation with an invalid rounding mode | with `--refine-dyadic` |
| A6 | `cec8aa5998` | `--refine-arithmetic` no longer assumes that `get()` returns a constant rounding mode (found by this validation, see below); [draft issue 06](../../../../../../doc/upstream-drafts/issue-06-refine-arith-nonconstant-rm/ISSUE.md) | always on |

A6 sits at the tip, not next to A5, because C1 reformatted `refine_arithmetic.cpp`, and moving the 18-line fix below the reformat would mean porting it by hand. When the PRs are split for upstream, it goes with A5.

Left out on purpose (experiments, not PR candidates): `--polynorm`, `--polynorm-shifts`, `--dyadic-lsb-cells`, `--dyadic-class-lemmas`. They stay on `paper-v1/basis-experiments`.

Defects found and fixed while assembling the stack (details in [the experiment log](../../../../../../doc/foundations/cbmc-experiment-log.md), 2026-12-20/21):

- **Lemma dedup completeness bug in C1 and D3.** Lemmas were deduplicated per operation pair. With a symbolic rounding mode, each lemma's premise fixes `rm` to one model value, so the pair never got lemmas for the other modes. The key now includes the rounding mode when it is symbolic. Tests: `refine-congruence-valid-rounding-mode`, `refine-congruence-invalid-rounding-mode`.
- **A6.** See below.

## Results

### CBMC's own tests ([superset-cbmc-tests.md](superset-cbmc-tests.md), script [run_superset_cbmc_tests.sh](../../../run_superset_cbmc_tests.sh), `JOBS=2`, about 9 min)

| Stage | Result |
|---|---|
| unit, default suite | **673 test cases, 15,115,720 assertions, all pass** |
| unit `[dyadic]` / `[dyadic_lazy_comm]` / `[fmul_symmetry]` | pass (17 / 2 / 1 test cases) |
| regression/cbmc CORE (as CMake runs it: `-X smt-backend`, `--validate-goto-model --validate-ssa-equation`) | **1379 tests, 0 failed** |
| the superset's feature directories (31) | 79 tests, 0 failed |
| every Float*/float* directory (57, 75 tests) under S-eager, S-refine (all C flags), S-dyadic and S-dyadic with sharing | **0 differ from the expected verdict** |

The first run of the script had two unit failures and one differential failure:

- **Unit failures.** `is_goto_binary` and the OSX fat binary reader read data files relative to `unit/`. The script ran the unit binary from elsewhere; it now runs it from `unit/`, as CMake does. These were not CBMC defects.
- **`Float-no-simp9` under `--refine-arithmetic`.** cbmc aborted with an invariant failure (`to_constant_expr`, exit 134). The abort is the same on unmodified develop, on the 6.11.0 release and on 6.6.0. With `--no-simplify`, the model value of the rounding mode is an expression, not a constant. Fixed in A6: the value is simplified, and a mode that is still not constant gets the exact circuit. Test: `Float-no-simp9/test_refine_arithmetic.desc`. All three refinement modes now prove it in under a second.

### Non-vacuity: mutants ([mutants/](mutants/), [queue](../../../theory/superset_queue.sh))

Each mutant was applied to the hand code by [mutant_proof.sh](../../../mutant_proof.sh) or [foc_mutant_proof.sh](../../../foc_mutant_proof.sh). Afterwards the hand code was restored, and `git status` was clean. Timeouts: UAV 900 s, FOC 600 s. S-dyadic is `--refine-dyadic --share-float-ops --share-commutative` with MiniSat. S-refine-cad is every C flag with CaDiCaL. FOC runs use real arithmetic (`FOC_MUL_UF=0`).

| Proof | Mutation | S-dyadic | S-refine-cad |
|---|---|---|---|
| `uav_10_step_modes` | `>` for `>=` in `uav_latch_select` | FAIL 68 s | FAIL 71 s |
| `uav_12_step_rudder` | washout regrouped into one statement | FAIL 76 s | FAIL 77 s |
| `uav_14_step_gps` | `safe_div(tan_phi, vg) * g` → `safe_div(tan_phi * g, vg)` | FAIL 171 s | no verdict (900 s) |
| `foc_10f_step_park` | `alpha*cos` → `alpha*sin` | FAIL 3.6 s | FAIL 10.8 s |
| `foc_11a_step_invpark` | `cos*q` → `sin*q` | FAIL 3.5 s | FAIL 8.6 s |
| `foc_11a_step_invpark` | `sin*d` → `sin*q` | FAIL 2.1 s | FAIL 7.6 s |
| `foc_11a_step_invpark` | `sin*d` → `d*sin` (**correct** commuted control) | PASS 1.8 s | PASS 2.4 s |
| `foc_14_step_vlim` | `factor*q` → `factor*d` | FAIL 13.2 s | FAIL 26.7 s |
| `foc_14_step_vlim` | `hypot(d, q)` → `hypot(d, d)` | FAIL 13.3 s | FAIL 10.4 s |
| `foc_14_step_vlim` | `factor*q` → `q*factor` (**correct** commuted control) | PASS 2.7 s | PASS 17.1 s |

Every wrong mutant that gets a verdict FAILs, and both correct controls PASS. The GPS mutant under S-refine-cad has no verdict. That is a performance gap, not a soundness one: on the unmutated proof, the gap ablation needed the C3+C4 pair and CaDiCaL to prove GPS at all ([refine-gap-ablation](../refine-gap-ablation/README.md)).

### Smoke ([smoke.md](smoke.md), [smoke-foc-real.md](smoke-foc-real.md); 300 s, `-j2`, 2000 MB)

| Proof | S-default | S-eager-cad | S-refine-cad | S-dyadic | S-dyadic-cad |
|---|---|---|---|---|---|
| `blinky_04_led_inductive` | ✓ 1 s | ✓ 1 s | ✓ 1 s | ✓ 1 s | ✓ 1 s |
| `blinky_05_master_inductive` | ✓ 1 s | ✓ 1 s | ✓ 1 s | ✓ 1 s | ✓ 1 s |
| `uav_02_math_blocks` | TO | ✓ 13 s | ✓ 1 s | TO | ✓ 1 s |
| `uav_04_washout_block` | TO | ✓ 0 s | ✓ 0 s | ✓ 0 s | ✓ 0 s |
| `uav_10_step_modes` | ✓ 71 s | ✓ 70 s | ✓ 70 s | ✓ 67 s | ✓ 60 s |
| `foc_10f_step_park` (real) | | TO | ✓ 5 s | ✓ 3 s | ✓ 4 s |
| `foc_11a_step_invpark` (real) | | TO | ✓ 3 s | ✓ 2 s | ✓ 3 s |
| `foc_14_step_vlim` (real) | | TO | ✓ 22 s | ✓ 3 s | ✓ 5 s |

The two timeouts outside the S-eager-cad FOC column match the fork's own results on the Ryzen (run 20261220-0819):

- **`uav_02` under S-dyadic.** Fork D (MiniSat) needs 488–494 s; D-cad needs 0.6 s.
- **`uav_04` under S-default.** Upstream eager bit-blasting with CaDiCaL (A-cad) needs 227 s.

The three FOC cones are the commuted-product cones. Only the congruence features prove them, and with C1+C2 the classic refinement proves them as well as `--refine-dyadic` does.

The mutant and smoke runs used the `4d835382f9` builds. A6 changes only the case where the rounding mode's model value is not a constant, which does not occur in these proofs. CBMC's own tests above ran on `cec8aa5998`.

## Reproducing

```
SUPERSET_TESTS=1 test/cbmc/bench/build_variants.sh superset superset-cad
test/cbmc/bench/run_superset_cbmc_tests.sh                      # CBMC's own tests, about 3–5 min on 8 cores
test/cbmc/bench/reproduce.py --suite superset                   # the benchmark suite (592 runs with paper-ryzen-final)
test/cbmc/bench/theory/superset_queue.sh                        # the mutants and smoke runs above (paths are this machine's)
```

## Follow-up (2026-12-22): why S-refine-cad does not prove EKF

On the Ryzen paper-v1 run, Ruc-gap-cad proves `uav_13_step_ekf` in 119 s, but S-refine-cad times out. S-refine-cad has the same flags plus crosswise congruence and int-point. I checked EKF on this machine at 900 s with CaDiCaL ([ekf-check/](ekf-check/)):

| Binary and flags | Result |
|---|---|
| superset, gap flags (crosswise built into `--refine-congruence`), no int-point | TIMEOUT |
| prototype `f34cf82a77`, gap flags + `--refine-congruence-comm` (crosswise) | TIMEOUT |
| prototype, gap flags + `--refine-int-point` | **✓ 181 s** |

Crosswise congruence is what costs EKF, in both implementations, so the superset's reimplementation is not at fault. This is a real trade-off: crosswise is needed for the commuted-product FOC cones (Park, inverse Park, vlim, qloop) and blocks EKF. For upstream, C1 should therefore keep crosswise behind its own opt-in flag (as the prototype's `--refine-congruence-comm` does) rather than always on inside `--refine-congruence`.

## Ryzen 7 5800X: the `paper-ryzen-final` suite (`runs/paper-v1`, 2026-12-21)

**CBMC's own tests** ([superset-cbmc-tests.md](../../../runs/paper-v1/superset-cbmc-tests.md), 16 jobs) give the same counts as above on a tree built from scratch at `cec8aa5998`: unit 673/673, CORE 1379/1379, Float* differential 0 differences in all 4 modes.

**Benchmarks** (592 cells; S-* rows proved / run):

| Part | S-default | S-eager-cad | S-refine(-cad) | S-dyadic | S-dyadic-cad |
|---|---|---|---|---|---|
| UAV, all 14 (900 s) | | 9 | 10 / 11 | **13** | 12 |
| UAV NaN-tolerant, 10 hard (900 s) | | | – / 7 | 9 | 9 |
| FOC, 46 with UF (900 s) | | 44 | | | 44 |
| FOC real arithmetic, 20 cones (900 s) | | 12 | – / 18 | 10 | **20** |
| FOC 6 hard real cones (3600 s, 8 GB) | | 3 | – / 5 | 3 | **6** |
| FOC 3 monoliths, UF / real (900 s) | | 1 / 0 | – / 1, 0 (cad) | | 1 / 1 |
| Blinky, 6 (300 s) | 6 | 6 | – / 6 | 6 | 6 |

- **S-dyadic-cad proves all 6 hard real-arithmetic FOC cones.** Filters takes 262 s, Clarke 323 s and qloop 84 s. The previous best on these three was 384–1838 s (Bzb, Ax-cad), and they had been open until now.
- **S-dyadic reproduces fork D on UAV.** It proves 13 of 14, with EKF in 124 s against D's 109 s.
- **Still open:** EKF with the NaN-tolerant harness (nothing proves it, even at 3600 s), `uav_20_master_inductive`, `foc_10_step_modes` and `foc_10b_step_idq`.
- **S-refine-cad loses EKF because of crosswise congruence.** See the follow-up above.

## Post-freeze controls (`runs/paper-v1-controls`, Ryzen 7 5800X)

44 single runs, no errors. Binaries: frozen superset `cec8aa5998` (dyadic) and split superset `47639f8d83` (S2-*).

| Question | Result |
|---|---|
| Do the recommended Float32 flags work on the split build? | S2-refine-cad proves 9/10 hard UAV (EKF 115 s, GPS 51 s, lateral 91 s; longitudinal times out). S2-refine (MiniSat) 8/10. |
| Does commutative matching cost EKF on the split build? | Yes: S2-refine-comm-cad times out on EKF at 900 s. |
| Which hard FOC cones need dyadic, which need matching? (3600 s) | Dyadic without matching: filters 262 s, Clarke 317 s, Park 2 s; inverse Park, qloop, vlim time out. S2-refine-cad: Clarke 1308 s, Park 2 s; the rest time out. |
| NaN-tolerant EKF without matching (3600 s) | Dyadic without matching proves it in 1089 s; S2-refine-cad times out. Every paper-v1 configuration with matching timed out. |

So commutative matching costs EKF under both classic and dyadic refinement, and the dyadic enclosures (not matching) are what prove filters and Clarke.
