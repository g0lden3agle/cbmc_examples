# `--refine-arithmetic` fails an invariant when the rounding mode is not simplified to a constant

**Status:** draft, not filed. Found on 2026-12-21 by the Float* differential run of the `cand/upstream-superset` validation ([results](../../../test/cbmc/bench/experiments/results/upstream-superset/README.md)).

## Reproduce

```
cd regression/cbmc/Float-no-simp9
cbmc --floatbv --no-simplify --refine-arithmetic main.c
```

Aborts (exit 134) with

```
Invariant check failed
File: ../src/util/std_expr.h:3148 function: to_constant_expr
Condition: expr.is_constant()
Reason: Precondition
```

Seen on develop a48c7a531c, on the 6.11.0 release and on the distribution's 6.6.0. The test itself (without `--refine-arithmetic`) passes. Backtrace: `bv_refinementt::check_SAT(approximationt &)` ← `check_SAT()` ← `dec_solve`.

## Cause

`check_SAT(approximationt &)` in `src/solvers/refinement/refine_arithmetic.cpp` reads the model value of the operation's rounding mode with `to_constant_expr(get(float_op.rounding_mode()))`. With `--no-simplify` the rounding-mode operand is an expression over `__CPROVER_rounding_mode` (set by `fesetround` in this test), and `get()` substitutes the model values but returns the expression unsimplified.

## Fix (commit on `cand/upstream-superset`)

Simplify the value of `get()`; if it is still not a constant, treat the rounding mode as unknown and use the exact circuit, as is already done for an invalid rounding mode (A5 / issue 05). Test: `regression/cbmc/Float-no-simp9/test_refine_arithmetic.desc`. With the fix, `Float-no-simp9` passes under `--refine-arithmetic`, `--refine-arithmetic --refine-congruence` and `--refine-dyadic`, in under a second.

Depends on issue 05: the fix sends a non-constant rounding mode to the same exact-circuit path.
