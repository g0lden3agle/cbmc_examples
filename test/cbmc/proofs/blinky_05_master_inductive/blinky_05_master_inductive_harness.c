/*
 * Stage 5 Master TDD Proof: Infinite-Horizon (t -> infinity) Full Bisimulation
 *
 * Combined with blinky_01_init (base case), proves by mathematical induction
 * that for EVERY reachable controller state at any tick t >= 0:
 *   1. 1 step of blinky_step() produces bit-exact g_blinky_led_out and
 *      g_blinky_osc_out matching X2C_Update().
 *   2. The post-step states continue to satisfy blinky_all_states_coupled().
 */
#include <assert.h>

#include "x2c_blinky_mbd_helper.h"

#include "blinky.c"
#include "blinky_state_map.h"

void harness(void)
{
    mbd_blinky_set_nondet_all_states();

#if BLINKY_LED_STATE_MAPPED && BLINKY_OSC_STATE_MAPPED
    blinky_init();
    hand_blinky_set_nondet_led_state();
    hand_blinky_set_nondet_osc_state();
    __CPROVER_assume(blinky_all_states_coupled());

    mbd_blinky_step();
    blinky_step();

    assert(g_blinky_led_out == mbd_blinky_get_led());
    assert(g_blinky_osc_out == mbd_blinky_get_osc());
    assert(blinky_all_states_coupled());
#else
    blinky_init();

    mbd_blinky_step();
    blinky_step();

    assert(g_blinky_led_out == mbd_blinky_get_led());
    assert(g_blinky_osc_out == mbd_blinky_get_osc());
    assert((BLINKY_LED_STATE_MAPPED && BLINKY_OSC_STATE_MAPPED) &&
           "Map static LED & Oscillator states in test/cbmc/include/blinky_state_map.h");
#endif
}
