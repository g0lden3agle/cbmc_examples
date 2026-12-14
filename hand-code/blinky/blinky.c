/*
 * Hand-coded C99 / MISRA C:2012 / BARR-C:2018 refactor of the X2C Blinky model.
 *
 * Implements two independent periodic signal generators @ Ts = 100 us:
 *   1. LED blinker: ~7.93 Hz sine wave (0.5 amplitude) driving an inverted
 *      zero-crossing comparator (LED on while sine < 0).
 *   2. Relaxation oscillator: Q30/Q15 integrator with +-0.5 Schmitt-trigger
 *      hysteresis feedback and a 1-tick unit-delay loop breaker.
 */
#include "blinky.h"

#include <stdbool.h>

#include "q15_trig.h"

/* Q15 / Q30 fixed-point scaling constants */
#define Q15_SHIFT (15U)
#define Q15_ROUND_HALF (16384)
#define Q15_MAX_SYMMETRIC (32767)
#define BAM16_WRAP_MASK (0xFFFFU)

/*
 * LED sine-generator & zero-crossing parameters (matching X2C model tuning):
 *   - delta_phi = 6554  (2 * Ts * f_max in Q15, for Ts = 100 us, f_max = 1000 Hz)
 *   - frequency = 262   (0.008 * f_max = 8 Hz nominal in Q15)
 *   - amplitude = 16384 (0.5 in Q15)
 */
#define LED_SINE_DELTA_PHI_Q15 (6554)
#define LED_SINE_FREQ_Q15 (262)
#define LED_SINE_AMPLITUDE_Q15 (16384)
#define LED_OUT_OFF_Q15 ((int16_t)0)
#define LED_OUT_ON_Q15 ((int16_t)32767)

/*
 * Relaxation-oscillator parameters:
 *   - Initial integrator output I0 = +0.5 (16384 in Q15, 536870912 in Q30)
 *   - Discrete integral gain b0 = 164 (Ki = 50.0, Ts = 100 us in Q15)
 *   - Hysteresis thresholds = +-0.5 (+-16384 in Q15)
 *   - Anti-windup Q30 rail = 32767 * 2^15 = 1073709056
 */
#define OSC_INIT_Q30 (536870912)
#define OSC_KI_GAIN_Q15 (164)
#define OSC_THRESH_UP_Q15 ((int16_t)16384)
#define OSC_THRESH_DOWN_Q15 ((int16_t)-16384)
#define OSC_RAIL_POS_Q15 ((int16_t)32767)
#define OSC_RAIL_NEG_Q15 ((int16_t)-32767)
#define OSC_LIMIT_Q30 (1073709056)

int16_t g_blinky_led_out = 0;
int16_t g_blinky_osc_out = 0;

/*
 * Module-private persistent state.
 *
 * s_led_phase_bam16 stores the 16-bit two's-complement angle as an unsigned
 * modular accumulator [0x0000, 0xFFFF] so full-circle wrap-around never
 * triggers signed overflow or narrowing-cast warnings.
 */
static uint16_t s_led_phase_bam16 = 0U;
static bool s_osc_started = false;
static int32_t s_osc_integrator_q30 = OSC_INIT_Q30;
static int16_t s_osc_pending_out = 0;
static bool s_osc_hyst_neg = false;

/*
 * Portable arithmetic right-shift by 15 bits (Q30 -> Q15 floor scaling).
 * Uses unsigned shifting via bitwise complement identity on negative numbers
 * to satisfy MISRA C:2012 Rule 10.1 and avoid C99 implementation-defined shifts.
 */
static int32_t asr15_s32(const int32_t value)
{
    int32_t result = 0;

    if (value >= 0)
    {
        const uint32_t uval = (uint32_t)value;
        const uint32_t shifted = uval >> Q15_SHIFT;
        result = (int32_t)shifted;
    }
    else
    {
        const int32_t inverted = -1 - value;
        const uint32_t uval = (uint32_t)inverted;
        const uint32_t shifted = uval >> Q15_SHIFT;
        result = -1 - (int32_t)shifted;
    }

    return result;
}

static int16_t clamp_q15_symmetric(const int32_t value)
{
    int32_t clamped = value;

    if (clamped > Q15_MAX_SYMMETRIC)
    {
        clamped = Q15_MAX_SYMMETRIC;
    }
    else if (clamped < -Q15_MAX_SYMMETRIC)
    {
        clamped = -Q15_MAX_SYMMETRIC;
    }
    else
    {
        /* Value already lies within symmetric Q15 bounds [-32767, +32767]. */
    }

    return (int16_t)clamped;
}

static void step_led_path(void)
{
    const int32_t raw_step_q30 = ((int32_t)LED_SINE_DELTA_PHI_Q15 * (int32_t)LED_SINE_FREQ_Q15) + Q15_ROUND_HALF;
    const int32_t phase_step_s32 = asr15_s32(raw_step_q30);
    const uint32_t phase_step_u32 = (uint32_t)phase_step_s32;
    const uint32_t next_phase_sum = (uint32_t)s_led_phase_bam16 + phase_step_u32;
    const uint32_t next_phase_wrapped = next_phase_sum & BAM16_WRAP_MASK;

    s_led_phase_bam16 = (uint16_t)next_phase_wrapped;

    const int16_t unit_sine_q15 = q15_sin_bam16(s_led_phase_bam16);
    const int32_t scaled_q30 = ((int32_t)LED_SINE_AMPLITUDE_Q15 * (int32_t)unit_sine_q15) + Q15_ROUND_HALF;
    const int32_t scaled_q15 = asr15_s32(scaled_q30);
    const int16_t sine_wave_q15 = clamp_q15_symmetric(scaled_q15);

    /* X2C AutoSwitch maps Switch >= 0 to In1 (LED off) and Switch < 0 to In3 (LED on). */
    if (sine_wave_q15 >= 0)
    {
        g_blinky_led_out = LED_OUT_OFF_Q15;
    }
    else
    {
        g_blinky_led_out = LED_OUT_ON_Q15;
    }
}

static void step_oscillator_path(void)
{
    /*
     * Latch the previous tick's Schmitt-trigger output before integrating so
     * the feedback loop has the exact 1-sample delay of X2C's LoopBreaker block.
     */
    const int16_t feedback_q15 = s_osc_pending_out;
    g_blinky_osc_out = feedback_q15;

    if (!s_osc_started)
    {
        s_osc_integrator_q30 = OSC_INIT_Q30;
        s_osc_started = true;
    }

    /* ZOH integrator outputs the pre-step accumulator state, then integrates current input. */
    int32_t y_q15 = asr15_s32(s_osc_integrator_q30);
    s_osc_integrator_q30 += (int32_t)OSC_KI_GAIN_Q15 * (int32_t)feedback_q15;

    if (y_q15 > Q15_MAX_SYMMETRIC)
    {
        y_q15 = Q15_MAX_SYMMETRIC;
        if (s_osc_integrator_q30 > OSC_LIMIT_Q30)
        {
            s_osc_integrator_q30 = OSC_LIMIT_Q30;
        }
    }
    else if (y_q15 < -Q15_MAX_SYMMETRIC)
    {
        y_q15 = -Q15_MAX_SYMMETRIC;
        if (s_osc_integrator_q30 < -OSC_LIMIT_Q30)
        {
            s_osc_integrator_q30 = -OSC_LIMIT_Q30;
        }
    }
    else
    {
        /* Output within [-32767, +32767]; anti-windup clamp does not engage. */
    }

    const int16_t integrator_out_q15 = (int16_t)y_q15;

    if (integrator_out_q15 >= OSC_THRESH_UP_Q15)
    {
        s_osc_hyst_neg = true;
    }
    else if (integrator_out_q15 < OSC_THRESH_DOWN_Q15)
    {
        s_osc_hyst_neg = false;
    }
    else
    {
        /* Inside [-16384, +16383] hysteresis band; hold previous Schmitt-trigger state. */
    }

    if (s_osc_hyst_neg)
    {
        s_osc_pending_out = OSC_RAIL_NEG_Q15;
    }
    else
    {
        s_osc_pending_out = OSC_RAIL_POS_Q15;
    }
}

void blinky_init(void)
{
    g_blinky_led_out = 0;
    g_blinky_osc_out = 0;

    s_led_phase_bam16 = 0U;
    s_osc_started = false;
    s_osc_integrator_q30 = OSC_INIT_Q30;
    s_osc_pending_out = 0;
    s_osc_hyst_neg = false;
}

void blinky_step(void)
{
    step_led_path();
    step_oscillator_path();
}
