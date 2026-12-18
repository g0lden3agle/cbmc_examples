/*
 * Amplitude-invariant Clarke and Park transforms.
 */
#ifndef FOC_TRANSFORMS_H
#define FOC_TRANSFORMS_H

#include "foc_types.h"

/* alpha = ia, beta = (ia + 2 ib) / sqrt(3) from two phase currents (ia + ib + ic = 0). */
foc_ab_t foc_clarke(q31_t ia, q31_t ib);

/* sin and cos of one angle, evaluated once and shared by Park and inverse Park. */
foc_sincos_t foc_sincos(q31_t angle);

/* Stationary to rotating frame: d = alpha cos + beta sin, q = beta cos - alpha sin. */
foc_dq_t foc_park(foc_ab_t in, foc_sincos_t sc);

/* Rotating to stationary frame: alpha = d cos - q sin, beta = d sin + q cos. */
foc_ab_t foc_inv_park(foc_dq_t in, foc_sincos_t sc);

#endif /* FOC_TRANSFORMS_H */
