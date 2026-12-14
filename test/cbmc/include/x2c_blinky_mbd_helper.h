#ifndef X2C_BLINKY_MBD_HELPER_H
#define X2C_BLINKY_MBD_HELPER_H

#include <stdbool.h>
#include <stdint.h>

void mbd_blinky_init(void);
void mbd_blinky_step(void);

int16_t mbd_blinky_get_led(void);
int16_t mbd_blinky_get_osc(void);

/*
 * Fast-forwards X2C's internal blocks into an arbitrary valid/reachable MBD
 * pre-state (wiring constant parameters and valid internal pointers first via
 * mbd_blinky_init(), then populating dynamic state fields nondeterministically).
 */
void mbd_blinky_set_nondet_led_state(void);
void mbd_blinky_set_nondet_all_states(void);

/* Read-only scalar accessors for X2C's active internal state variables */
int16_t mbd_state_led_phi(void);
bool mbd_state_osc_enable_old(void);
int32_t mbd_state_osc_i_old(void);
int16_t mbd_state_osc_pending_out(void);
bool mbd_state_osc_hyst_is_neg(void);

#endif /* X2C_BLINKY_MBD_HELPER_H */
