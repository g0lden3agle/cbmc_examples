/*
 * Stage 3 TDD Proof: Black-Box Full Oscillator Ramp & Hysteresis Flip (220 ticks)
 *
 * Pure black-box I/O check: runs long enough from reset for X2C's Q15/Q30
 * integrator (b0 = 164, I0 = +16384) to ramp down past Thresh_down (-16384)
 * around Tick ~202 and flip bOsc_out from -32767 to +32767.
 */
#include <assert.h>

#include "blinky.h"
#include "x2c_blinky_mbd_helper.h"

#include "SinGen_FiP16.h"

#ifndef OSC_CYCLE_TICKS
#define OSC_CYCLE_TICKS 220u
#endif

/* No-op stubs for SinGen on this oscillator-only proof */
void SinGen_FiP16_Init(SINGEN_FIP16 *block)
{
    (void)block;
}

void SinGen_FiP16_Update(SINGEN_FIP16 *block)
{
    (void)block;
}

void harness(void)
{
    mbd_blinky_init();
    blinky_init();

    for (unsigned tick = 0u; tick < (unsigned)OSC_CYCLE_TICKS; tick++)
    {
        mbd_blinky_step();
        blinky_step();

        assert(g_blinky_osc_out == mbd_blinky_get_osc());
    }
}
