# Draft issue: `--refine-arithmetic` is unsound with a non-constant rounding mode

**Status:** draft only. Nothing has been filed on diffblue/cbmc. The full evidence is in [results/refine-arith-rounding-bug/](../../../test/cbmc/bench/experiments/results/refine-arith-rounding-bug/README.md), with the reproducer [main.c](../../../test/cbmc/bench/experiments/results/refine-arith-rounding-bug/main.c).

## Summary

In the reproducer, the rounding mode is nondeterministic: either round to nearest or round toward zero. `x * y` rounds differently under the two modes, so the assertion has a counterexample.

| Mode | Result |
|---|---|
| default (eager) | finds the counterexample: `VERIFICATION FAILED` |
| `--refine-arithmetic` | reports **`VERIFICATION SUCCESSFUL`** |

This happens on cbmc 6.6.0, on release 6.11.0 and on develop.

## Cause

`bv_refinementt::check_SAT` (`src/solvers/refinement/refine_arithmetic.cpp`, floatbv branch) reads the rounding mode from the current model. It then makes two mistakes:

1. It adds the point lemma `op0 = o0 ∧ op1 = o1 ⇒ result = fl_rm(o0 ∘ o1)` without the rounding mode in the premise.
2. When it gives up on an operation, it builds the exact circuit with the model's rounding mode fixed as a constant, instead of using the literals of the rounding-mode operand.

Either way, the result is constrained as if the rounding mode were whatever the first spurious model picked.

## Fix

The fix is commit A5 of `cand/upstream-superset` on meowFlute/cbmc; see [results/upstream-superset/](../../../test/cbmc/bench/experiments/results/upstream-superset/README.md):

- put `rm_bv = rm_value` in the point lemma's premise;
- build the exact circuit with the rounding-mode operand's literals;
- if the model's rounding mode is not a valid value, go straight to the exact circuit.

Regression test: `regression/cbmc/refine-arith-symbolic-rounding/`, which expects `VERIFICATION FAILED` both by default and with `--refine-arithmetic`.
