# Draft issue: `ieee_floatt::operator/=` rounds wrongly when the dividend is subnormal

**Status:** draft only. Nothing has been filed on diffblue/cbmc.

## Summary

`ieee_floatt::operator/=` (`src/util/ieee_float.cpp`) gives the wrong result when the dividend is subnormal. Two things go wrong:

- It does not normalize the dividend's significand.
- It drops the remainder of the integer division, which is the sticky bit.

As a result, the quotient can reach `align()` with too few significant bits, and it gets rounded wrongly. The bit-level dividers do not have this problem: upstream fixed `float_utilst::div` and `float_bvt::div` for the same case in 91a9ec3f1b and b80a2f8862. `regression/cbmc/Float-div-subnormal` comes from that fix. `ieee_floatt` was not changed.

Everything that evaluates a division on constants goes through `ieee_floatt`, so this bug affects:

- **constant folding** (`simplify_expr`): CBMC folds the division to the wrong constant and reports a false counterexample;
- **`--refine-arithmetic`**: the refinement loop checks the solver's model with `ieee_floatt`. It treats the correct value as spurious, adds the exact circuit, and then reports a FAILURE that is not real;
- **`--refine-dyadic`** on the fork, for the same reason. This is fixed there by a separate evaluator, see below.

## Reproducers

Tested on diffblue develop `a48c7a531c` (`cbmc --version`: `6.11.0 (cbmc-6.11.0-378-ga48c7a531c)`):

| Input | Command | Result | Expected |
|---|---|---|---|
| [`const_fold.c`](const_fold.c): `const float r = 0x1p-149f / 0x1.8p-126f; assert(r == 0x1.555556p-24f);` | `cbmc const_fold.c` | **VERIFICATION FAILED**. The goto program shows `ASSERT ieee_float_equal(r, 7.947286e-8)`, i.e. `r` was folded to `0x1.555554p-24f`, one ULP low. | SUCCESSFUL. gcc prints `0x1.555556p-24` for the same division. |
| [`refine_arith.c`](refine_arith.c): the same division on nondeterministic inputs fixed by `__CPROVER_assume` | `cbmc refine_arith.c` | SUCCESSFUL | SUCCESSFUL |
| same | `cbmc refine_arith.c --refine-arithmetic` | **VERIFICATION FAILED** | SUCCESSFUL |
| upstream `regression/cbmc/Float-div-subnormal/main.c` | `cbmc main.c --refine-arithmetic` | **FAILED: r4, r6, r7** (`float`, `__CPROVER_floatbv[7][2]`, `__CPROVER_floatbv[14][8]`) | 9/9 SUCCESS, as without the option |

## Cause

After the special cases, the code does this:

```cpp
exponent-=other.exponent;
fraction*=power(2, spec.f);
fraction*=power(2, spec.f);   // "to account for error"
exponent-=spec.f;
fraction/=other.fraction;     // remainder discarded
align();
```

The dividend's `fraction` has the hidden bit only when the dividend is normal. A subnormal dividend with `k` leading zeros therefore has `k` fewer quotient bits. When `k` is close to `spec.f`, the quotient has at most `spec.f` significant bits. Then there are no guard or round bits left for `align()`, and the discarded remainder (the sticky bit) cannot be recovered. In the example, `0x1p-149f` has `k = 22`. The truncated quotient rounds to `0x1.555554p-24` instead of `0x1.555556p-24`.

## Proposed fix

Do in `ieee_floatt::operator/=` what `float_utilst::div` already does:

1. Shift the dividend's significand left until it is at least `2^spec.f`, and lower the exponent by the same amount.
2. Scale it by `2^(spec.f + 3)`, so that the quotient has at least `spec.f + 3` significant bits (significand, guard, round).
3. If the remainder is non-zero, set bit 0 of the quotient (the sticky bit). Bit 0 lies strictly below the round bit.

Then let `align()` round as before.

The fork already uses this algorithm in `ieee_float_eval_div` (`src/solvers/refinement/dyadic_interval.cpp`, branch `fix/dyadic-div-subnormal` of meowFlute/cbmc, to be tagged `paper-v1/dyadic-mra`). It is tested against:

- every `Float-div-subnormal` case;
- `float_utilst::div` across specials, subnormals, the largest finite value and all four rounding modes, in the formats `[7][2]`, `[14][8]` and binary32;
- the host FPU on 20,000 random binary32 pairs, biased toward subnormal dividends.

All 24,770 assertions agree. On the fork:

- `--refine-dyadic` now proves `Float-div-subnormal` 9/9; the new test is `test_refine_dyadic.desc`.
- Constant folding is still wrong on the fork, because the fork does not change `ieee_float.cpp`; `const_fold.c` still fails there.

The upstream fix belongs in `ieee_float.cpp` itself. It is commit A2 of the `cand/upstream-superset` stack.

Suggested regression tests:

- `const_fold.c` as a new `Float-div-subnormal-const` test;
- a `--refine-arithmetic` `.desc` in `Float-div-subnormal/`.

## Duplicate search (to do before filing)

Search diffblue/cbmc issues for "subnormal division", "ieee_floatt divide", and "Float-div-subnormal refine-arithmetic".
