/*
 * Signal bundles and configuration records shared by the FOC modules. Every signal is Q31 per unit.
 */
#ifndef FOC_TYPES_H
#define FOC_TYPES_H

#include "q31.h"

/* Stationary two-axis (alpha, beta) quantity. */
typedef struct
{
    q31_t alpha;
    q31_t beta;
} foc_ab_t;

/* Rotating two-axis (d, q) quantity. */
typedef struct
{
    q31_t d;
    q31_t q;
} foc_dq_t;

/* Three phase quantities. */
typedef struct
{
    q31_t a;
    q31_t b;
    q31_t c;
} foc_abc_t;

/* sin and cos of one electrical angle, evaluated once per sample. */
typedef struct
{
    q31_t sin;
    q31_t cos;
} foc_sincos_t;

#endif /* FOC_TYPES_H */
