# `--refine-arithmetic` is unsound with a non-constant rounding mode (found 2026-12-17)

**Status:** reproduced locally; not reported anywhere. Candidate for PR1 (small bug fix + regression test).

## Reproducer

[main.c](main.c): the rounding mode is nondeterministic (to nearest or toward zero), and `x * y` rounds differently under the two. The assertion holds only under round-to-nearest, so the program has a counterexample (round toward zero).

| Binary | default | `--refine-arithmetic` | `--refine-dyadic` |
|---|---|---|---|
| distro cbmc 6.6.0 | FAILED (correct) | **SUCCESSFUL (wrong)** | n/a |
| release 6.11.0 | FAILED | **SUCCESSFUL (wrong)** | n/a |
| develop `231236a902` (+ prototype, flag off or on) | FAILED | **SUCCESSFUL (wrong)** | n/a |
| fork `9cfe6859de` | FAILED | **SUCCESSFUL (wrong)** | FAILED (correct) |

With the assertion flipped to the round-toward-zero value (so the counterexample needs round-to-nearest), `--refine-arithmetic` happens to answer correctly: whether the bug shows depends on which rounding mode the first spurious model picks.

## Cause (upstream `src/solvers/refinement/refine_arithmetic.cpp`, `check_SAT` for `floatbv`)

The rounding mode is read from the current model (`get(float_op.rounding_mode())`), and then:

1. the point lemma `op0 == o0 ∧ op1 == o1 ⇒ result == fl_rm(o0 ∘ o1)` is **not conditioned on the rounding mode**, and
2. on giving up, the exact circuit is built with `float_utils.rounding_mode_bits.set(rounding_mode)`, i.e. **with the model's rounding mode as a constant**, instead of the rounding-mode operand's literals.

Both constrain the result as if the rounding mode were fixed to whatever the model picked. When the program's rounding mode is a constant (the usual case after symex) this is harmless.

## Fix sketch

- Add `rm_bv == rm_value` (the rounding-mode operand, `a.op2_bv`) to the point lemma's premise.
- Build the exact circuit with rounding-mode bits derived from `a.op2_bv` (as `boolbvt::convert_floatbv_op` does via `float_utilst::rounding_mode_bitst`), not a constant.
- Regression test: `main.c` above, expecting `VERIFICATION FAILED` with `--refine-arithmetic`.

The fork's dyadic path already conditions on the rounding mode, which is why `--refine-dyadic` is correct here.
