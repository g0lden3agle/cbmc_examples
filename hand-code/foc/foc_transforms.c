/*
 * Clarke and Park transforms (ISO C99).
 */
#include "foc_transforms.h"

#include "foc_tuning.h"

foc_ab_t foc_clarke(q31_t ia, q31_t ib)
{
    foc_ab_t out;

    out.alpha = ia;
    out.beta = q31_add(q31_scale(ia, FOC_K_CLARKE_A, 31U), q31_scale(ib, FOC_K_CLARKE_B, FOC_K_CLARKE_B_SHIFT));
    return out;
}

foc_sincos_t foc_sincos(q31_t angle)
{
    foc_sincos_t out;

    out.sin = q31_sin(angle);
    out.cos = q31_cos(angle);
    return out;
}

foc_dq_t foc_park(foc_ab_t in, foc_sincos_t sc)
{
    foc_dq_t out;

    out.d = q31_add(q31_mul(in.alpha, sc.cos), q31_mul(in.beta, sc.sin));
    out.q = q31_sub(q31_mul(in.beta, sc.cos), q31_mul(in.alpha, sc.sin));
    return out;
}

foc_ab_t foc_inv_park(foc_dq_t in, foc_sincos_t sc)
{
    foc_ab_t out;

    out.alpha = q31_sub(q31_mul(in.d, sc.cos), q31_mul(in.q, sc.sin));
    out.beta = q31_add(q31_mul(sc.sin, in.d), q31_mul(sc.cos, in.q));
    return out;
}
