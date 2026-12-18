/*
 * Over-current protection with a latch that holds until the controller is disabled.
 */
#ifndef FOC_PROTECTION_H
#define FOC_PROTECTION_H

#include <stdbool.h>

#include "q31.h"

typedef struct
{
    bool latched; /* fault of the previous sample */
} foc_protection_t;

void foc_protection_init(foc_protection_t *p);

/* True when the current vector (id, iq) has reached the trip level. */
bool foc_over_current(q31_t id, q31_t iq);

/*
 * Update the latch and return the fault flag of this sample: the fault is set by over-current, held while enabled,
 * and cleared (with the latch) when 'enable' is false.
 */
bool foc_protection_step(foc_protection_t *p, bool enable, bool over_current);

#endif /* FOC_PROTECTION_H */
