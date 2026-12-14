/*
 * Public interface for the Blinky fixed-point signal generator module.
 *
 * Exposes a periodic LED drive output and an independent relaxation-oscillator
 * square-wave output as module globals.
 */
#ifndef BLINKY_H
#define BLINKY_H

#include <stdint.h>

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
