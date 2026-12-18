/*
 * PI controller (ISO C99).
 */
#include "foc_pi.h"

void foc_pi_init(foc_pi_t *pi)
{
    pi->integral = 0;
}

q31_t foc_pi_step(foc_pi_t *pi, const foc_pi_config_t *cfg, q31_t err, q31_range_t limits, bool enable)
{
    q31_t out = 0;

    if (enable)
    {
        const int64_t y_p = q31_shift_right(q31_wide_mul(cfg->kp_q31, err), cfg->kp_shift);
        const int64_t y = y_p + q31_shift_right(pi->integral, 31U);
        bool hold = false;

        if (y > (int64_t)limits.hi)
        {
            out = limits.hi;
            hold = (err > 0);
        }
        else if (y < (int64_t)limits.lo)
        {
            out = limits.lo;
            hold = (err < 0);
        }
        else
        {
            out = (q31_t)y;
        }

        if (!hold)
        {
            q31_acc_add(&pi->integral, q31_wide_mul(cfg->ki_ts, err));
        }
    }
    else
    {
        pi->integral = 0;
    }
    return out;
}
