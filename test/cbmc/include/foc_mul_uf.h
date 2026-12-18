#ifndef FOC_MUL_UF_H
#define FOC_MUL_UF_H

/*
 * Proof-side multiplication and division abstraction for the FOC equivalence proofs
 * (see test/cbmc/stubs/foc_mul_uf.c and test/cbmc/README.md, "FOC").
 *
 * The generated "UF" copies of hand-code/foc/q31.c and of the X2C blocks Mult, Gain, L2Norm, PT1, PILimit, uI, Div
 * and CommonFcts.h (bench/foc_uf_gen.sh) call these instead of the C operators `*` and `/`, so that the SAT solver does
 * not have to prove two separately built 32x32 multipliers (or 64-bit dividers) equal.
 */

#include <stdint.h>

/* a * b: any commutative function of the two operands with the properties of the product (sign, zero, bounds, the
 * power-of-two special case); the same operands always give the same result. Operands must be int32 values. */
int64_t foc_mul64(int64_t a, int64_t b);

/* n / d (d != 0): any function of (n, d); the same operands always give the same result. */
int64_t foc_div64(int64_t n, int64_t d);

/* a * b of two floats (the one float multiplication of each input and output conversion): any function of the two
 * operand bit patterns; the same operands always give the same result. Not commutative. */
float foc_fmul(float a, float b);

#endif /* FOC_MUL_UF_H */
