/*
 * Over-current latch (ISO C99).
 */
#include "foc_protection.h"

#include "foc_tuning.h"

void foc_protection_init(foc_protection_t *p)
{
    p->latched = false;
}

bool foc_over_current(q31_t id, q31_t iq)
{
    return q31_hypot(id, iq) >= FOC_I_TRIP;
}

bool foc_protection_step(foc_protection_t *p, bool enable, bool over_current)
{
    p->latched = enable && (over_current || p->latched);
    return p->latched;
}
