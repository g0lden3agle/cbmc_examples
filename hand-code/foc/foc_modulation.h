/*
 * Voltage limitation, DC-bus compensation and min-max (zero-sequence injection) modulation.
 */
#ifndef FOC_MODULATION_H
#define FOC_MODULATION_H

#include <stdbool.h>

#include "foc_types.h"

/* Radius of the voltage circle the dq voltage must stay inside: 0.95 vdc / sqrt(3). */
q31_t foc_voltage_circle(q31_t vdc);

/* Scale v down onto the circle of the given radius when |v| exceeds it; leave it untouched otherwise. */
foc_dq_t foc_limit_voltage(foc_dq_t v, q31_t radius);

/* Modulation index: v divided by the circle radius, so that a vector on the circle has magnitude 1.0. */
foc_dq_t foc_bus_compensate(foc_dq_t v, q31_t radius);

/* Inverse Clarke: phase quantities from alpha and beta. */
foc_abc_t foc_inv_clarke(foc_ab_t in);

/* Add the common-mode term -(max + min) / 2 to all three phases. */
foc_abc_t foc_min_max_inject(foc_abc_t m);

/* Duty cycles in [0, 1): 1/2 + 0.95/sqrt(3) m, saturated just below 1.0; exactly 1/2 when not active. */
foc_abc_t foc_duties(foc_abc_t m, bool active);

#endif /* FOC_MODULATION_H */
