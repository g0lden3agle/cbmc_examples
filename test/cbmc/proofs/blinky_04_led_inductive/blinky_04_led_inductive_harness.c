/*
 * Stage 4 TDD Proof: All-Angles Inductive LED Sub-Proof (~1 s)
 *
 * Instead of waiting >60 s to unroll 630+ ticks from phi = 0 to hit the first
 * LED toggle, this 1-step inductive harness verifies g_blinky_led_out and the
 * next-tick LED phase across ALL 65,536 possible Q15 phase angles at once.
 *
 * Includes blinky.c directly so internal states in hand-code/blinky/blinky.c
 * stay `static` in production builds. Map your static LED state in
 * test/cbmc/include/blinky_state_map.h and set BLINKY_LED_STATE_MAPPED to 1.
 */
#include <assert.h>

#include "x2c_blinky_mbd_helper.h"

#include "blinky.c"
#include "blinky_state_map.h"

void harness(void)
{
    mbd_blinky_set_nondet_led_state();

#if BLINKY_LED_STATE_MAPPED
    blinky_init();
    hand_blinky_set_nondet_led_state();
    __CPROVER_assume(blinky_led_states_coupled());

    mbd_blinky_step();
    blinky_step();

    assert(g_blinky_led_out == mbd_blinky_get_led());
    assert(blinky_led_states_coupled());
#else
    blinky_init();

    mbd_blinky_step();
    blinky_step();

    assert(g_blinky_led_out == mbd_blinky_get_led());
    assert(BLINKY_LED_STATE_MAPPED && "Map your static LED state in test/cbmc/include/blinky_state_map.h");
#endif
}
