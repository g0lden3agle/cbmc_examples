#ifndef FOC_CONTRACT_H
#define FOC_CONTRACT_H

/*
 * The input contract of the FOC controller (doc/foc/controller_interface.md,
 * section 6), as proof assumptions: ia, ib, vdc and w_ref are finite and
 * |x * scale| < 2^63 (the float -> int64 conversion in Real2Int is undefined
 * otherwise); theta_enc, enable and closed_loop are unrestricted.
 *
 * The scales are the hand code's (foc_tuning.h); foc_01_init asserts that the
 * generated model's Real2Int scales are the same floats.
 */

#include <math.h>
#include <stdint.h>

#include "foc_ctrl_io.h"
#include "foc_tuning.h"

float nondet_float(void);
int32_t nondet_int32(void);
uint8_t nondet_uint8(void);

/*
 * float(x * scale) < 2^63 exactly when the exact product (a float times a float is exact in a double: 48 bits) is
 * below 2^63 - 2^38: the next float below 2^63 is 2^63 - 2^39 and 2^63 - 2^38 itself rounds up, to even. Written
 * with a double product so that the assumption does not itself overflow a float (CBMC's float overflow check).
 */
#define FOC_PRODUCT_LIMIT 9223371761976868864.0

#ifdef FOC_FLOAT_UF
/*
 * Proofs with the float multiplication abstracted (foc_fmul, stubs/foc_mul_uf.c): the contract is stated on the
 * rounded float product, which is what foc_fmul stands for: float(x * scale) < 2^63 exactly when the exact product is
 * below 2^63 - 2^38 (see above). The product is the same table entry the conversions then use.
 */
float foc_fmul(float a, float b);

static inline int foc_in_contract(float x, float scale)
{
    const float p = foc_fmul(x, scale);

    return __CPROVER_isfinitef(x) && __CPROVER_isfinitef(p) && (fabsf(p) < 9223372036854775808.0f);
}
#else
static inline int foc_in_contract(float x, float scale)
{
    return __CPROVER_isfinitef(x) && (fabs((double)x * (double)scale) < FOC_PRODUCT_LIMIT);
}
#endif

static inline float nondet_foc_float(float scale)
{
    const float x = nondet_float();

    __CPROVER_assume(foc_in_contract(x, scale));
    return x;
}

static inline foc_ctrl_in_t nondet_foc_ctrl_in(void)
{
    foc_ctrl_in_t in;

    in.ia = nondet_foc_float(FOC_CURRENT_TO_Q31);
    in.ib = nondet_foc_float(FOC_CURRENT_TO_Q31);
    in.vdc = nondet_foc_float(FOC_VOLTAGE_TO_Q31);
    in.w_ref = nondet_foc_float(FOC_SPEED_TO_Q31);
    in.theta_enc = nondet_int32();
    in.enable = nondet_uint8();
    in.closed_loop = nondet_uint8();
    return in;
}

#endif /* FOC_CONTRACT_H */
