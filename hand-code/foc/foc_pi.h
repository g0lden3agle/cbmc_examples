/*
 * Discrete PI controller with output limits and conditional-integration anti-windup.
 */
#ifndef FOC_PI_H
#define FOC_PI_H

#include <stdbool.h>

#include "q31.h"

/* Gains: kp = kp_q31 / 2^kp_shift, and ki_ts = Ki Ts (Q31, below 1.0). */
typedef struct
{
    q31_t kp_q31;
    uint32_t kp_shift;
    q31_t ki_ts;
} foc_pi_config_t;

/* Integrator state, Q62. */
typedef struct
{
    int64_t integral;
} foc_pi_t;

void foc_pi_init(foc_pi_t *pi);

/*
 * y = kp e + I, limited to 'limits'. I += ki Ts e unless the output is limited and e would push it further
 * into the limit. While disabled the output is 0 and the integrator is cleared, so enabling starts from y = kp e.
 */
q31_t foc_pi_step(foc_pi_t *pi, const foc_pi_config_t *cfg, q31_t err, q31_range_t limits, bool enable);

#endif /* FOC_PI_H */
