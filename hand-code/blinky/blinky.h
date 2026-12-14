/*
 * Public interface for the Blinky fixed-point signal generator module.
 *
 * Exposes a periodic LED drive output and an independent relaxation-oscillator
 * square-wave output as module globals.
 */
#ifndef BLINKY_H
#define BLINKY_H

#include <stdint.h>

/*
 * User Configuration
 *
 * These are the physical units you'd see in the real world.
 *
 * LED_BLINK_FREQ_MILLI_HZ is in millihertz (1000 = 1.000 Hz; e.g. 500 = 0.5 Hz,
 * 1500 = 1.5 Hz, 8000 = 8.0 Hz), valid up to 65535 mHz without overflowing
 * 32-bit compile-time math. Because the LED uses a 16-bit phase accumulator,
 * achieved blink rates quantize to multiples of (BLINKY_TICK_RATE_HZ / 65536)
 * (~0.153 Hz at a 10 kHz tick rate).
 */
#define BLINKY_TICK_RATE_HZ (10000)              /* Periodic call rate of blinky_step() [Hz] */
#define LED_BLINK_FREQ_MILLI_HZ (UINT32_C(8000)) /* Target LED blink frequency [mHz]         */
#define LED_DUTY_CYCLE_PCT (50U)                 /* Target LED ON duty cycle [0..100 %]      */
#define OSC_INTEGRAL_GAIN (50)                   /* Oscillator ramp gain Ki [1/s]            */
#define OSC_HYST_THRESHOLD_PCT (50)              /* Hysteresis trip level [1..100 % of FS]   */

/*
 * Derived Fixed-Point Constants (computed at compile time, zero float math)
 */
#define LED_FULL_CYCLE_COUNTS (UINT32_C(65536))
#define LED_PHASE_WRAP_MASK (UINT32_C(0xFFFF))
#define LED_MILLI_HZ_PER_HZ (UINT32_C(1000))
#define LED_PHASE_STEP                                                                                                 \
    (((LED_BLINK_FREQ_MILLI_HZ * LED_FULL_CYCLE_COUNTS) +                                                              \
      (((uint32_t)BLINKY_TICK_RATE_HZ * LED_MILLI_HZ_PER_HZ) / UINT32_C(2))) /                                         \
     ((uint32_t)BLINKY_TICK_RATE_HZ * LED_MILLI_HZ_PER_HZ))
#define LED_OFF_THRESHOLD                                                                                              \
    ((((UINT32_C(100) - (uint32_t)LED_DUTY_CYCLE_PCT) * LED_FULL_CYCLE_COUNTS) + UINT32_C(50)) / UINT32_C(100))
#define LED_OUT_OFF ((int16_t)0)
#define LED_OUT_ON ((int16_t)32767)

/*
 * Oscillator ramp operates in Q30 (scale = 2^30) so Q15 gain * Q15 output
 * accumulates directly without signed bit-shifts (MISRA C:2012 Rule 10.1).
 */
#define Q15_SCALE (INT32_C(32768))
#define OSC_THRESHOLD (((((int32_t)OSC_HYST_THRESHOLD_PCT * Q15_SCALE) + INT32_C(50)) / INT32_C(100)) * Q15_SCALE)
#define OSC_STEP_GAIN                                                                                                  \
    ((((int32_t)OSC_INTEGRAL_GAIN * Q15_SCALE) + ((int32_t)BLINKY_TICK_RATE_HZ / INT32_C(2))) /                        \
     (int32_t)BLINKY_TICK_RATE_HZ)
#define OSC_OUT_LOW ((int16_t)-32767)
#define OSC_OUT_HIGH ((int16_t)32767)

/* LED command output in Q15 format (0 = off, 32767 = on); updated by init/step. */
extern int16_t g_blinky_led_out;

/* Relaxation-oscillator output in Q15 format (-32767, 0, or +32767); updated by init/step. */
extern int16_t g_blinky_osc_out;

/*
 * Reset internal controller states and clear both global outputs.
 *
 * Precondition:  None.
 * Postcondition: g_blinky_led_out == 0, g_blinky_osc_out == 0, and internal
 *                phase and ramp states are reset to power-on defaults.
 * Side effects:  Mutates g_blinky_led_out, g_blinky_osc_out, and module-private
 *                state. Not reentrant; call once before enabling the periodic
 *                control task or ISR.
 */
void blinky_init(void);

/*
 * Execute one 100 us periodic control step for the LED and oscillator paths.
 *
 * Precondition:  blinky_init() has been called at least once since startup.
 * Postcondition: g_blinky_led_out and g_blinky_osc_out hold the new tick outputs.
 * Side effects:  Mutates g_blinky_led_out, g_blinky_osc_out, and module-private
 *                state. Not thread- or ISR-reentrant; invoke from a single
 *                periodic context.
 */
void blinky_step(void);

#endif /* BLINKY_H */
