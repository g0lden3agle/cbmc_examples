/*
 * X7 diagnostic: nco_first_toggle.c without the mod-2^16 wrap (uint32 phase, no mask). Before the first toggle
 * (tick 631, phase 631*52 = 32812 < 65536) the phase never wraps, so the answer is the same; this separates
 * "acceleration cannot handle the wrap" from "acceleration does not fire at all".
 */
#include <assert.h>
#include <stdint.h>

#include "blinky.h"

#ifndef FIRST_TOGGLE_BOUND
#define FIRST_TOGGLE_BOUND 700u
#endif

void harness(void)
{
    uint32_t phase = 0U;
    uint32_t t = 0U;

    while (phase <= LED_OFF_THRESHOLD)
    {
        phase = phase + LED_PHASE_STEP;
        t++;
    }
    assert(t <= FIRST_TOGGLE_BOUND);
}
