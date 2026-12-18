/*
 * Modulation chain from the dq voltage command to the phase duty cycles (ISO C99).
 */
#include "foc_modulation.h"

#include "foc_tuning.h"

q31_t foc_voltage_circle(q31_t vdc)
{
    return q31_scale(vdc, FOC_K_VOLTAGE_CIRCLE, 31U);
}

foc_dq_t foc_limit_voltage(foc_dq_t v, q31_t radius)
{
    /* radius / |v| reaches 1.0 (saturates) exactly when |v| <= radius, which then leaves v unchanged */
    const q31_t factor = q31_div(radius, q31_hypot(v.d, v.q));
    foc_dq_t out;

    out.d = q31_mul(v.d, factor);
    out.q = q31_mul(factor, v.q);
    return out;
}

foc_dq_t foc_bus_compensate(foc_dq_t v, q31_t radius)
{
    foc_dq_t out;

    out.d = q31_div(v.d, radius);
    out.q = q31_div(v.q, radius);
    return out;
}

foc_abc_t foc_inv_clarke(foc_ab_t in)
{
    const q31_t half_a = q31_neg_half(in.alpha);
    const q31_t k_beta = q31_scale(in.beta, FOC_K_SQRT3_HALF, 31U);
    foc_abc_t out;

    out.a = in.alpha;
    out.b = q31_add(k_beta, half_a);
    out.c = q31_sub(half_a, k_beta);
    return out;
}

static q31_t max3(const foc_abc_t *m)
{
    const q31_t ab = (m->a >= m->b) ? m->a : m->b;

    return (ab >= m->c) ? ab : m->c;
}

static q31_t min3(const foc_abc_t *m)
{
    const q31_t ab = (m->a <= m->b) ? m->a : m->b;

    return (ab <= m->c) ? ab : m->c;
}

foc_abc_t foc_min_max_inject(foc_abc_t m)
{
    const q31_t offset = q31_neg_half(q31_add(max3(&m), min3(&m)));
    foc_abc_t out;

    out.a = q31_add(offset, m.a);
    out.b = q31_add(m.b, offset);
    out.c = q31_add(m.c, offset);
    return out;
}

/* 1/2 + k v saturated to [0, FOC_DUTY_MAX]; the sum is formed and limited once (no intermediate saturation) */
static q31_t duty_of(q31_t m)
{
    static const q31_range_t duty_range = {0, FOC_DUTY_MAX};
    const int64_t centred = (int64_t)q31_scale(m, FOC_K_VOLTAGE_CIRCLE, 31U) + (int64_t)FOC_DUTY_HALF;

    return q31_clamp(centred, duty_range);
}

foc_abc_t foc_duties(foc_abc_t m, bool active)
{
    foc_abc_t out;

    out.a = active ? duty_of(m.a) : FOC_DUTY_HALF;
    out.b = active ? duty_of(m.b) : FOC_DUTY_HALF;
    out.c = active ? duty_of(m.c) : FOC_DUTY_HALF;
    return out;
}
