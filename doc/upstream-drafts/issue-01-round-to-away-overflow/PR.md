# Draft PR: overflow to infinity under ROUND_TO_AWAY

*Draft, not opened. Fixes the issue in [ISSUE.md](ISSUE.md).*

## Title

Float rounding: ROUND_TO_AWAY overflows to infinity

## Body

IEEE 754-2008 §7.4: under the round-to-nearest attributes (roundTiesToEven and roundTiesToAway) an overflowing result becomes ±infinity; only the directed modes saturate to the largest finite value. `float_utilst::rounder` and `float_bvt::rounder` listed only `round_to_even` among the modes that overflow to infinity, so with `__CPROVER_rounding_mode == 4` an overflowing `+`, `-`, `*` or `/` gave ±(largest finite value). The constant folder (`ieee_floatt`) already gives infinity, so symbolic and constant evaluation disagreed.

This adds `round_to_away` to `overflow_to_inf` in both encodings, and a regression test (`regression/cbmc/Float-overflow-round-to-away`) that checks `+`, `*` and `-` under mode 4, and that round-toward-zero still saturates.

- [ ] Each commit message has a non-empty body, explaining why the change was made.
- [x] Regression or unit tests are included.
- [ ] Ran `clang-format` on the changed lines.
- [x] Fix built and tested on develop `a48c7a531c` (2026-12-20).

## Changes

[fix.patch](fix.patch): 2 hunks, `src/solvers/floatbv/float_utils.cpp` and `src/solvers/floatbv/float_bv.cpp`. New test: [pr-regression-test/Float-overflow-round-to-away/](pr-regression-test/Float-overflow-round-to-away/) (copy to `regression/cbmc/`).

## Testing (2026-12-20, develop `a48c7a531c` + fix.patch on a temporary local branch, since removed)

Build: `ninja cbmc unit` (Release, as configured in `~/cbmc-bench/develop-tip/build`). Single runs, 2 GB limit.

| check | before fix (develop) | with fix |
|---|---|---|
| new `regression/cbmc/Float-overflow-round-to-away` (`test.pl -c cbmc`) | FAIL: 3 of 4 assertions (the round-toward-zero control passes) | **OK** |
| same test with `--z3` (`float_bvt` path) | FAIL | **VERIFICATION SUCCESSFUL** |
| reproducers `rna_overflow.c`, `rna_overflow_ops.c` (`+`, `*`, `/`), default and `--z3` | FAILURE (`r = 0x7F7FFFFF`) | **SUCCESS** |
| `rna_overflow_constant.c` (constant folding, control) | SUCCESS | SUCCESS |
| `regression/cbmc/Float*` and `float*`: 56 directories, 71 tests (incl. `Float-round-to-away`, `Float-rounding*`, `Float-round-overflow-double` and the `test_smt.desc` variants) | – | 68 OK, 3 skipped (`smt-backend` tags), 0 failed |
| unit `[core][solvers][floatbv]`, `[float_utils]`, `[ieee_float]`, `[float_approximation]` | – | 24,966 + 164 + 99 + 2 assertions, all pass |

Not run: the full `regression/cbmc` suite, the `--cprover-smt2`/new-SMT profiles, and `clang-format` on the two changed lines.

Supporting evidence: the X6 exhaustive simulation of the binary16 `mul` CNF (`cbmc_examples/test/cbmc/bench/experiments/results/x6-fmul-symmetry/README.md`) found the mismatches against `ieee_floatt` only on overflow, and only in mode 4.

## Status of the draft

- The test **fails on develop `a48c7a531c` today** (3 of 4 assertions; the round-toward-zero check passes), as intended.
- **Built and tested on develop** (table above). The fork it was found in was not touched; its guardrail forbids editing `float_utils`/`float_bv`.
- Still to do before opening: the full `regression/cbmc` suite and the SMT profiles; a duplicate search in the tracker; commit message body (why, and a pointer to IEEE 754-2008 §7.4).
- clang-format of the changed lines not yet run (upstream style for this file is pre-clang-format; run `git clang-format` before opening).
