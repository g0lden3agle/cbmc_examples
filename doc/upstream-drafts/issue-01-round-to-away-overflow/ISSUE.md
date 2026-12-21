# Draft issue: float overflow under ROUND_TO_AWAY gives the largest finite value instead of infinity

*Draft for diffblue/cbmc, 2026-12-19, updated 2026-12-20 (fix built and tested on develop). Not filed. Not yet searched for duplicates in the upstream tracker (no network access was used).*

## Title

Bit-blasted float arithmetic rounds overflow to the largest finite value under `ROUND_TO_AWAY` (should be ±infinity)

## Description

With `__CPROVER_rounding_mode == 4` (`ieee_floatt::ROUND_TO_AWAY`, IEEE 754-2008 roundTiesToAway), a floating-point `+`, `-`, `*` or `/` whose exact result overflows is encoded as ±(largest finite value) instead of ±infinity. roundTiesToAway is a round-to-nearest attribute, and IEEE 754-2008 §7.4 specifies that overflow under round-to-nearest delivers infinity with the sign of the intermediate result, as for roundTiesToEven.

CBMC's constant folder (`ieee_floatt`) does return infinity, so the result depends on whether the operands are constants:

```c
// rna_overflow.c
#include <assert.h>
#include <math.h>
float nondet_float(void);
int main(void)
{
  float x = nondet_float(), y = nondet_float();
  __CPROVER_assume(x == 1e30f && y == 1e30f);
  __CPROVER_rounding_mode = 4; /* ROUND_TO_AWAY */
  float r = x * y;
  assert(isinf(r));
  return 0;
}
```

```
$ cbmc rna_overflow.c --trace
[main.assertion.1] line 10 assertion isinf(r): FAILURE
  r=3.402823e+38f (01111111 01111111 11111111 11111111)
VERIFICATION FAILED
```

With `float x = 1e30f, y = 1e30f;` (constants) the same assertion holds (`rna_overflow_constant.c`).

Reproduced with:
- develop `a48c7a531c` (6.11.0-378), default SAT back end (`float_utilst`), and with `--z3` (`float_bvt` lowering): FAILED;
- the cbmc 6.6.0 Ubuntu package: FAILED;
- `rna_overflow_ops.c`: the same for `+`, `*` and `/`.

## Cause

`float_utilst::rounder` (`src/solvers/floatbv/float_utils.cpp`, around line 1417) and `float_bvt::rounder` (`src/solvers/floatbv/float_bv.cpp`, around line 1675) decide between "overflow to infinity" and "overflow to the largest finite value" with

```cpp
overflow_to_inf = round_to_even
               || (round_to_plus_inf && !sign)
               || (round_to_minus_inf && sign);
```

`round_to_away` is missing, so under ROUND_TO_AWAY `set_to_max` is taken. (The `round_to_away` bit itself exists and is used for the rounding decision a few hundred lines earlier.)

## Related upstream work

136b9eb450 (2026-04-27, "Fix ROUND_TO_AWAY rounding decision in float_bvt", test `regression/cbmc/Float-round-to-away`) fixed the *rounding decision* under mode 4 for in-range results. The overflow path described here is separate and still wrong on develop `a48c7a531c`. `Float-round-to-away` passes before and after the fix proposed below.

## Proposed fix

Add `round_to_away` to `overflow_to_inf` in both places: [fix.patch](fix.patch) (against develop `a48c7a531c`), plus the regression test in [pr-regression-test/](pr-regression-test/). See [PR.md](PR.md).

## Impact

Only programs that set `__CPROVER_rounding_mode` to 4. C's `fesetround` has no ties-away mode, so this needs the CPROVER variable or a front end that maps to it. The result is a wrong (finite) value, which can make a correct assertion fail (as above) or a wrong one pass (e.g. `assert(!isinf(x * y))`).

## How it was found

By an exhaustive check of the `_Float16` multiplier CNF that CBMC emits, compared against `ieee_floatt` on random operand pairs: 12,742 of 100,096 random pairs in mode 4 overflowed to 0x7BFF instead of 0x7C00. Every one of them was an overflow case, and no in-range result differed (experiment X6 of a change-of-basis study; unit test `unit/solvers/floatbv/fmul_symmetry.cpp` on a local branch).
