/*
 * Periodic Blinky signal generator (ISO C99 / MISRA C:2012 / BARR-C:2018).
 *
 * Runs at a nominal sample rate of f_tick = 10 kHz (Ts = 100 us) using plain
 * integer accumulators with no lookup tables or signed bit-shifts:
 *   1. LED blinker: 16-bit wrapping phase accumulator (NCO) driving a
 *      configurable-duty square wave.
 *   2. Relaxation oscillator: signed Q30 triangle-ramp accumulator bouncing
 *      between +-OSC_THRESHOLD with a 1-tick output delay.
 */
#include "blinky.h"

#include <stdint.h>

/*
 * LED Blinker Tuning (16-bit phase accumulator, full cycle = 65536 counts)
 *
 *   Frequency:  LED_PHASE_STEP = round(f_blink_hz * 65536 / f_tick_hz)
 *               At f_tick = 10 kHz (Ts = 100 us):
 *                 52U -> ~7.93 Hz (630.15 ticks / ~63 ms per half-period)
 *                 13U -> ~1.98 Hz
 *                 66U -> ~10.07 Hz
 *
 *   Duty cycle: LED is ON whenever s_led_phase > LED_HALF_CYCLE.
 *               LED_HALF_CYCLE = round((1 - duty) * 65536)
 *                 0x8000U -> 50% duty
 *                 0xC000U -> 25% duty (on for upper quarter-cycle)
 *                 0x4000U -> 75% duty (on for upper three-quarters)
 */
#define LED_PHASE_STEP (52U)
#define LED_PHASE_WRAP_MASK (0xFFFFU)
#define LED_HALF_CYCLE (0x8000U)
#define LED_OUT_OFF ((int16_t)0)
#define LED_OUT_ON ((int16_t)32767)

/*
 * Relaxation Oscillator Tuning (Q30 triangle ramp with +-hysteresis)
 *
 *   Half-period (ticks) ~= (2 * OSC_THRESHOLD) / (OSC_STEP_GAIN * 32767) + 1
 *   At f_tick = 10 kHz (Ts = 100 us), the defaults below correspond to an
 *   integral gain of Ki = 50.0 with +-0.5 thresholds (~201.5 ticks / ~24.8 Hz):
 *     - Increase OSC_STEP_GAIN (or decrease OSC_THRESHOLD) to oscillate faster.
 *     - Operating directly in Q30 integer units avoids signed bit-shifts
 *       (MISRA C:2012 Rule 10.1).
 */
#define OSC_THRESHOLD (536870912)
#define OSC_STEP_GAIN (164)
#define OSC_OUT_LOW ((int16_t)-32767)
#define OSC_OUT_HIGH ((int16_t)32767)

int16_t g_blinky_led_out = 0;
int16_t g_blinky_osc_out = 0;

static uint16_t s_led_phase = 0U;
static int32_t s_osc_ramp = OSC_THRESHOLD;
static int16_t s_osc_next_out = 0;

/*
 * Advance the LED blinker by one tick using a 16-bit wrapping phase counter:
 *   phase_next = (phase + LED_PHASE_STEP) mod 65536
 *
 * Think of s_led_phase as a clock hand sweeping 0..65535 around a full blink
 * cycle; turning the LED on whenever phase > LED_HALF_CYCLE produces a clean
 * square wave. Widening the addition to uint32_t and masking avoids overflow.
 */
static void step_led_blinker(void)
{
    const uint32_t sum = (uint32_t)s_led_phase + LED_PHASE_STEP;
    const uint32_t wrapped = sum & LED_PHASE_WRAP_MASK;

    s_led_phase = (uint16_t)wrapped;

    if (s_led_phase > LED_HALF_CYCLE)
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
    s_osc_ramp += (int32_t)OSC_STEP_GAIN * (int32_t)output;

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
