/*
 * Periodic Blinky signal generator (ISO C99 / MISRA C:2012 / BARR-C:2018).
 *
 * Uses plain integer accumulators with no lookup tables or signed bit-shifts:
 *   1. LED blinker: 16-bit wrapping phase accumulator (NCO) driving a
 *      configurable-frequency, configurable-duty square wave.
 *   2. Relaxation oscillator: signed Q30 triangle-ramp accumulator bouncing
 *      between +-OSC_THRESHOLD with a 1-tick output delay.
 */
#include "blinky.h"

#include <stdint.h>

int16_t g_blinky_led_out = 0;
int16_t g_blinky_osc_out = 0;

/* Module-private persistent state (8 bytes total). */
static uint16_t s_led_phase = 0U;
static int32_t s_osc_ramp = OSC_THRESHOLD;
static int16_t s_osc_next_out = 0;

/*
 * Advance the LED blinker by one tick using a 16-bit wrapping phase counter:
 *   phase_next = (phase + LED_PHASE_STEP) mod 65536
 *
 * Think of s_led_phase as a clock hand sweeping 0..65535 around a full blink
 * cycle; turning the LED on whenever phase > LED_OFF_THRESHOLD produces a
 * square wave with the configured duty cycle. Widening to uint32_t and masking
 * avoids overflow.
 */
static void step_led_blinker(void)
{
    const uint32_t sum = (uint32_t)s_led_phase + LED_PHASE_STEP;
    const uint32_t wrapped = sum & LED_PHASE_WRAP_MASK;

    s_led_phase = (uint16_t)wrapped;

    if ((uint32_t)s_led_phase > LED_OFF_THRESHOLD)
    {
        g_blinky_led_out = LED_OUT_ON;
    }
    else
    {
        g_blinky_led_out = LED_OUT_OFF;
    }
}

/*
 * Advance the relaxation oscillator by one tick:
 *   1. Output the previous tick's latched polarity (1-tick feedback delay).
 *   2. Integrate the triangle ramp: ramp_next = ramp + (OSC_STEP_GAIN * output).
 *   3. Compare the pre-step ramp against +-OSC_THRESHOLD (+-0.5 in Q30) so the
 *      next tick's polarity flips once the ramp crosses either boundary, and
 *      holds steady while inside the hysteresis band.
 */
static void step_oscillator(void)
{
    /* Publish the previous tick's command first (1-tick feedback delay). */
    const int16_t output = s_osc_next_out;
    const int32_t ramp_before = s_osc_ramp;

    g_blinky_osc_out = output;
    s_osc_ramp += OSC_STEP_GAIN * (int32_t)output;

    if (ramp_before >= OSC_THRESHOLD)
    {
        s_osc_next_out = OSC_OUT_LOW;
    }
    else if (ramp_before < -OSC_THRESHOLD)
    {
        s_osc_next_out = OSC_OUT_HIGH;
    }
    else
    {
        /* Inside hysteresis band; retain current output polarity. */
    }
}

void blinky_init(void)
{
    g_blinky_led_out = 0;
    g_blinky_osc_out = 0;

    s_led_phase = 0U;
    s_osc_ramp = OSC_THRESHOLD;
    s_osc_next_out = 0;
}

void blinky_step(void)
{
    step_led_blinker();
    step_oscillator();
}
