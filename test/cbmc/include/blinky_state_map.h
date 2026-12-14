#ifndef BLINKY_STATE_MAP_H
#define BLINKY_STATE_MAP_H

/*
 * Coupling-invariant mapping between hand-code/blinky/blinky.c's 3 `static`
 * variables (s_led_phase, s_osc_ramp, s_osc_next_out) and X2C's generated
 * DemoApplication internal block states.
 *
 * Included AFTER `#include "blinky.c"` in the inductive proof harnesses so
 * `blinky.c` keeps 100% `static` internal linkage in production builds.
 */

#include <stdbool.h>
#include <stdint.h>

#include "x2c_blinky_mbd_helper.h"

uint16_t nondet_uint16(void);
int16_t nondet_int16(void);
int32_t nondet_int32(void);
_Bool nondet_bool(void);

#define BLINKY_LED_STATE_MAPPED 1
#define BLINKY_OSC_STATE_MAPPED 1

/* Tight inductively closed ramp bounds: TH = 536870912, STEP = 5373788 */
#define HAND_OSC_STEP (5373788)
#define HAND_OSC_BOUND_NEAR (OSC_THRESHOLD + HAND_OSC_STEP)
#define HAND_OSC_BOUND_FAR (OSC_THRESHOLD + (2 * HAND_OSC_STEP))

static inline bool hand_osc_state_is_valid(void)
{
    bool valid = false;

    if (s_osc_next_out == 0)
    {
        /* Pre-first-tick reset state */
        valid = (s_osc_ramp == OSC_THRESHOLD);
    }
    else if (s_osc_next_out == OSC_OUT_LOW)
    {
        /* Ramping down toward -OSC_THRESHOLD */
        valid = (s_osc_ramp >= -HAND_OSC_BOUND_NEAR) && (s_osc_ramp <= HAND_OSC_BOUND_FAR);
    }
    else if (s_osc_next_out == OSC_OUT_HIGH)
    {
        /* Ramping up toward +OSC_THRESHOLD */
        valid = (s_osc_ramp >= -HAND_OSC_BOUND_FAR) && (s_osc_ramp <= HAND_OSC_BOUND_NEAR);
    }
    else
    {
        valid = false;
    }

    return valid;
}

static inline void hand_blinky_set_nondet_led_state(void)
{
    s_led_phase = nondet_uint16();
}

static inline bool blinky_led_states_coupled(void)
{
    /*
     * Map X2C's signed two's-complement Q15 angle [-32768, +32767] onto
     * unsigned s_led_phase [0, 65535] without overflowing casts.
     */
    const int32_t mbd_phi = (int32_t)mbd_state_led_phi();
    const int32_t expected_phase = (mbd_phi >= 0) ? mbd_phi : (mbd_phi + 65536);

    return (int32_t)s_led_phase == expected_phase;
}

static inline void hand_blinky_set_nondet_osc_state(void)
{
    s_osc_ramp = nondet_int32();
    s_osc_next_out = nondet_int16();

    __CPROVER_assume(hand_osc_state_is_valid());
}

static inline bool blinky_osc_states_coupled(void)
{
    const bool mbd_started = mbd_state_osc_enable_old();
    const bool startup_coupled = (!mbd_started) && (s_osc_next_out == 0) && (s_osc_ramp == OSC_THRESHOLD);
    const bool running_coupled = mbd_started && (s_osc_ramp == mbd_state_osc_i_old()) &&
                                 (s_osc_next_out == mbd_state_osc_pending_out()) &&
                                 ((s_osc_next_out == OSC_OUT_LOW) == mbd_state_osc_hyst_is_neg());

    return hand_osc_state_is_valid() && (startup_coupled || running_coupled);
}

static inline bool blinky_all_states_coupled(void)
{
    return blinky_led_states_coupled() && blinky_osc_states_coupled();
}

#endif /* BLINKY_STATE_MAP_H */
