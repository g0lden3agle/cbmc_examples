/*
 * Stage 2 TDD Proof: Fast Black-Box Oscillator Startup (8 ticks)
 *
 * Pure black-box I/O check: links hand-code/blinky/blinky.c via blinky.h only
 * (internal `static` states are completely ignored).
 *
 * Exercises the oscillator's unit-delay startup transient (Tick 1 outputs 0,
 * Tick 2 latches -32767) in ~1.5 s for rapid `make trace` TDD iteration.
 */
#include <assert.h>

#include "blinky.h"
#include "x2c_blinky_mbd_helper.h"

#ifndef OSC_STARTUP_TICKS
#define OSC_STARTUP_TICKS 8u
#endif

void harness(void)
{
    mbd_blinky_init();
    blinky_init();

    for (unsigned tick = 0u; tick < (unsigned)OSC_STARTUP_TICKS; tick++)
    {
        mbd_blinky_step();
        blinky_step();

        assert(g_blinky_osc_out == mbd_blinky_get_osc());
    }
}
