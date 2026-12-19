/*
 * X7 (H9, CS8): does CBMC's loop acceleration reach the first LED toggle of blinky without unrolling 630+ ticks?
 * Steps the X2C model and the hand code together from reset until the LED output changes, then asserts the tick
 * count. FIRST_TOGGLE_BOUND is the claimed bound: large enough -> SUCCESS expected; too small -> FAIL expected.
 * Both sides are stepped in the same loop (a lock-step miter) and their LED outputs are also asserted equal.
 */
#include <assert.h>
#include <stdint.h>

#include "blinky.h"
#include "x2c_blinky_mbd_helper.h"

#include "SinGen_FiP16.h"

#ifndef FIRST_TOGGLE_BOUND
#define FIRST_TOGGLE_BOUND 700u
#endif

void harness(void)
{
    unsigned t = 0u;
    int16_t led0;

    mbd_blinky_init();
    blinky_init();
    led0 = g_blinky_led_out;

    while (g_blinky_led_out == led0)
    {
        mbd_blinky_step();
        blinky_step();
        assert(g_blinky_led_out == mbd_blinky_get_led());
        t++;
    }
    assert(t <= FIRST_TOGGLE_BOUND);
}
