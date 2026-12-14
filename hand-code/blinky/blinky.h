/**
 * @file blinky.h
 * @brief Public interface for the hand-coded Blinky fixed-point controller.
 *
 * Functional replacement for the X2C generated DemoApplication model, exposing
 * the LED drive signal and relaxation-oscillator waveform as module globals.
 */
#ifndef BLINKY_H
#define BLINKY_H

#include <stdint.h>

/**
 * @brief LED command output in Q15 fixed-point format (0 = off, 32767 = on).
 *
 * Updated on every call to blinky_init() and blinky_step().
 */
extern int16_t g_blinky_led_out;

/**
 * @brief Relaxation-oscillator square-wave output in Q15 format (-32767, 0, or +32767).
 *
 * Updated on every call to blinky_init() and blinky_step().
 */
extern int16_t g_blinky_osc_out;

/**
 * @brief Reset internal controller states and clear both global outputs.
 *
 * @pre  None.
 * @post g_blinky_led_out == 0, g_blinky_osc_out == 0, and internal phase and
 *       integrator states match power-on reset defaults.
 *
 * @warning Side effects: mutates g_blinky_led_out, g_blinky_osc_out, and
 *          module-private static state. Not reentrant; call once before
 *          enabling the periodic control ISR or task.
 */
void blinky_init(void);

/**
 * @brief Execute one 100 us periodic control step for the LED and oscillator paths.
 *
 * @pre  blinky_init() has been called at least once since startup.
 * @post g_blinky_led_out and g_blinky_osc_out reflect the new sample-tick outputs.
 *
 * @warning Side effects: mutates g_blinky_led_out, g_blinky_osc_out, and
 *          module-private static state. Not thread- or ISR-reentrant; invoke
 *          from a single periodic context.
 */
void blinky_step(void);

#endif /* BLINKY_H */
