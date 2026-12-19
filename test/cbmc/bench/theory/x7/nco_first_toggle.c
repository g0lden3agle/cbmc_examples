/*
 * X7 (H9, CS8), stripped harness: only the hand code's NCO phase accumulator (hand-code/blinky/blinky.c,
 * step_led_blinker), inlined as straight-line code in the loop body. phase' = (phase + STEP) mod 2^16; the LED is on
 * when phase > OFF_THRESHOLD. FIRST_TOGGLE_BOUND as in blinky_led_first_toggle.c.
 */
#include <assert.h>
#include <stdint.h>

#include "blinky.h"

#ifndef FIRST_TOGGLE_BOUND
#define FIRST_TOGGLE_BOUND 700u
#endif

void harness(void)
{
    uint16_t phase = 0U;
    uint32_t t = 0U;

    while ((uint32_t)phase <= LED_OFF_THRESHOLD)
    {
        phase = (uint16_t)(((uint32_t)phase + LED_PHASE_STEP) & LED_PHASE_WRAP_MASK);
        t++;
    }
    assert(t <= FIRST_TOGGLE_BOUND);
}
