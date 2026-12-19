# Regression tests for PR1b, `--share-float-ops` (Q6, 2026-12-19; done, untracked in the prototype clone)

**Why.** E3 ([../share-regression-full](../share-regression-full/README.md)) found that sharing fires in only 68 of the 1,007 CORE tests, and never on float arithmetic, which is what PR1b is mainly for. Scott decided (Q6) that the tests should be written in the prototype clone. Scope is PR1b, which is v5 (Q3), so the tests must pass on v5. None of them uses swapped operands, so v6's normalisation finds nothing in them either.

**The tests.** Six directories, in `~/cbmc-bench/refine-congruence/regression/cbmc/`. They are untracked, so the prototype diff hash `e0d9566c5c79` is unchanged. Saved as [../../patches/pr1b-regression-tests.patch](../../patches/pr1b-regression-tests.patch): 12 files, which apply to the clone's base commit 231236a902.

All six:
- run with `--share-float-ops --no-standard-checks --verbosity 8`;
- are tagged `CORE broken-z3-smt-backend broken-cprover-smt-backend no-new-smt`, as the suite's other SAT-only tests are;
- check the `operations shared: h of n` statistics line, plus per-operation `h/n` entries where those are the point.

| test | checks | expected |
|---|---|---|
| share-float-ops-float-arith | float `+ - * /` through copies of the operands share one circuit each | SUCCESS; 4 of 8 (each op 1/2) |
| share-float-ops-rounding-mode | nondeterministic rounding mode: not a candidate; different constant modes: not shared | both assertions FAILURE; 0 of 2 |
| share-float-ops-integer | integer `+ - * unary- << >> / %` (divisor 7) through copies | SUCCESS; 9 of 18 |
| share-float-ops-division | division and remainder by a possibly-zero divisor: not candidates | both assertions FAILURE; 0 of 0 |
| share-float-ops-typecast | float→double, int→float, float→int conversions, and `f * 0.5f` | SUCCESS; 4 of 8 (typecast 3/6, mult 1/2) |
| share-float-ops-different-ops | soundness control: swapped non-commutative operands, different operations | all 3 assertions FAILURE; 0 of 8 |

The FAILURE tests are the soundness checks: wrong sharing would make those assertions succeed. Writing the tests turned up one thing about CBMC itself: the simplifier rewrites integer `a - b` as `a + -b` before the formula is built. Integer subtraction therefore shows up as `+` and `unary-` in the statistics (`+ 2/4`, `unary- 2/4`), and the integer and control tests say so in their comments.

**Runs.**
- On v6 by hand (2026-12-19 ~08:58), then [run-v5-v6.sh](run-v5-v6.sh), [run.out](run.out) (09:00:44–09:00:53).
- That script switched the prototype source to v5 (diff sha1 `d57b6ecf6af6`), rebuilt, ran the tests, then switched back to v6 (`e0d9566c5c79`), rebuilt, and ran them again.
- Builds: `ninja -j2 cbmc`, 103 steps each, rc 0, 0 warnings ([build-v5.log](build-v5.log), [build-v6.log](build-v6.log)). They took 4 s each because ccache had both versions' objects.

Each phase used two profiles from `regression/cbmc/CMakeLists.txt`: the default CORE profile (`--validate-goto-model --validate-ssa-equation`, `-X smt-backend`) and the paths-lifo profile.

| binary | default profile | paths-lifo profile | log |
|---|---|---|---|
| v5 | 6/6 OK | 6/6 OK | [tests-v5.log](tests-v5.log), statistics [stats-v5.txt](stats-v5.txt) |
| v6 | 6/6 OK | 6/6 OK | [tests-v6.log](tests-v6.log), statistics [stats-v6.txt](stats-v6.txt) |

- **Statistics:** identical on v5 and v6. v6 only appends its "found only by commutative normalisation: 0" suffix.
- **SMT profiles:** with `test.pl -n`, both the cprover-smt2 and the new-SMT-backend profiles skip all 6.
- **Formatting:** `clang-format --style=file` leaves every `main.c` unchanged.
- **Feature check:** without `--share-float-ops`, share-float-ops-float-arith times out at 120 s (MiniSat); with it, it passes in 0.06 s. So the test exercises the feature, not just the statistics line (single run).

**Not done.**
- The tests were not run on a mutated implementation, for example one that ignores the rounding mode in the key. That the FAILURE tests would catch such bugs is argued in each test's comment, not demonstrated.
- Not run with CBMC's CMake/ctest harness, only with `test.pl` and the same flags.
- Not run on current develop.
- The statistics line's format is part of PR1b and may change in review; the tests match only its stable parts.
