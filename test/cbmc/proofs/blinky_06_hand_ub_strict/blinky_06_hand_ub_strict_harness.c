/*
 * Stage 6 Safety Proof: Strict C99 / MISRA UB & Inductive Invariant Check
 *
 * Verifies hand-code/blinky (blinky.c + q15_trig.c) in isolation with BOTH
 * --undefined-shift-check and --conversion-check turned back ON, proving zero
 * C undefined behavior and self-inductive state-invariant preservation across
 * all reachable states.
 */
#include <assert.h>

#include "blinky.c"
#include "blinky_state_map.h"

void harness(void)
{
    blinky_init();
    assert(hand_osc_state_is_valid());

    hand_blinky_set_nondet_led_state();
    hand_blinky_set_nondet_osc_state();

    blinky_step();

    assert(hand_osc_state_is_valid());
}
