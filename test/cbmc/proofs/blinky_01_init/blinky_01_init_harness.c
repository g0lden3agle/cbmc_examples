/*
 * Stage 1 TDD Proof: Reset / Initialization Base Case
 *
 * Verifies that blinky_init() produces identical initial extern outputs to
 * X2C_Init() with zero C undefined behavior. Once BLINKY_LED_STATE_MAPPED /
 * BLINKY_OSC_STATE_MAPPED are enabled in blinky_state_map.h, this harness also
 * verifies the base case of the inductive coupling invariant.
 */
#include <assert.h>

#include "x2c_blinky_mbd_helper.h"

#include "blinky.c"
#include "blinky_state_map.h"

void harness(void)
{
    mbd_blinky_init();
    blinky_init();

    assert(g_blinky_led_out == mbd_blinky_get_led());
    assert(g_blinky_osc_out == mbd_blinky_get_osc());

#if BLINKY_LED_STATE_MAPPED
    assert(blinky_led_states_coupled());
#endif

#if BLINKY_OSC_STATE_MAPPED
    assert(blinky_osc_states_coupled());
#endif
}
