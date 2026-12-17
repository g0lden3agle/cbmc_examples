/*
 * libm model for the UAV equivalence proofs: every libm function the
 * controllers call is an uninterpreted function (UF) of its argument bits,
 * except that a NaN argument is returned as the result (as glibc does).
 *
 * Why a UF: the X2C model and the hand code are compared, not libm. A UF is
 * deterministic (equal arguments give equal results, bit for bit) and
 * otherwise unconstrained, so a proof against it holds for every
 * deterministic libm, including whatever libm the target links. CBMC's own
 * math.c models are nondeterministic (two calls with the same argument may
 * return different values), which would make any two-implementation
 * comparison fail spuriously.
 *
 * Why NaN in -> that NaN out, written as a select and not as an assumption:
 * the controllers rely on NaN propagating through libm (NaN sensor -> NaN
 * estimate), and an __CPROVER_assume would tie every libm argument's whole
 * cone of influence into every proof (assumptions are never sliced away).
 * Which NaN comes out does not matter: NaN payloads are not part of the
 * equivalence contract, and no operation in either controller looks at them.
 *
 * Congruence is on argument bits, so f(+0) and f(-0) may differ.
 */
#include <math.h>

float __CPROVER_uninterpreted_sinf(float);
float __CPROVER_uninterpreted_cosf(float);
float __CPROVER_uninterpreted_asinf(float);
float __CPROVER_uninterpreted_sqrtf(float);
float __CPROVER_uninterpreted_atan2f(float, float);
float __CPROVER_uninterpreted_fmodf(float, float);

float sinf(float x)
{
    return isnan(x) ? x : __CPROVER_uninterpreted_sinf(x);
}

float cosf(float x)
{
    return isnan(x) ? x : __CPROVER_uninterpreted_cosf(x);
}

float asinf(float x)
{
    return isnan(x) ? x : __CPROVER_uninterpreted_asinf(x);
}

float sqrtf(float x)
{
    return isnan(x) ? x : __CPROVER_uninterpreted_sqrtf(x);
}

float atan2f(float y, float x)
{
    if (isnan(y))
    {
        return y;
    }
    return isnan(x) ? x : __CPROVER_uninterpreted_atan2f(y, x);
}

float fmodf(float x, float y)
{
    if (isnan(x))
    {
        return x;
    }
    return isnan(y) ? y : __CPROVER_uninterpreted_fmodf(x, y);
}
