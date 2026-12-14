#ifndef BLINKY_STATE_MAP_H
#define BLINKY_STATE_MAP_H

/*
 * Coupling-invariant mapping between hand-code/blinky/blinky.c `static` states
 * and X2C's generated DemoApplication internal block states.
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

/* Reachable Q30 accumulator envelope matching I_FiP16 anti-windup dynamics */
#define HAND_OSC_I_Q30_MIN (-1079082844)
#define HAND_OSC_I_Q30_MAX (1079115611)

static inline bool hand_osc_state_is_valid(void)
{
    bool valid = false;

    if (!s_osc_started)
    {
        valid = (s_osc_integrator_q30 == OSC_INIT_Q30) && (s_osc_pending_out == 0) && (!s_osc_hyst_neg);
    }
    else
    {
        const int16_t expected_out = s_osc_hyst_neg ? OSC_RAIL_NEG_Q15 : OSC_RAIL_POS_Q15;
        valid = (s_osc_integrator_q30 >= HAND_OSC_I_Q30_MIN) && (s_osc_integrator_q30 <= HAND_OSC_I_Q30_MAX) &&
                (s_osc_pending_out == expected_out);
    }

    return valid;
}

static inline void hand_blinky_set_nondet_led_state(void)
{
    s_led_phase_bam16 = nondet_uint16();
}

static inline bool blinky_led_states_coupled(void)
{
    /*
     * Map X2C's signed two's-complement Q15 angle [-32768, +32767] onto
     * BAM16 [0, 65535] without overflowing casts.
     */
    const int32_t mbd_phi = (int32_t)mbd_state_led_phi();
    const int32_t expected_bam16 = (mbd_phi >= 0) ? mbd_phi : (mbd_phi + 65536);

    return (int32_t)s_led_phase_bam16 == expected_bam16;
}

static inline void hand_blinky_set_nondet_osc_state(void)
{
    s_osc_started = nondet_bool();
    s_osc_integrator_q30 = nondet_int32();
    s_osc_pending_out = nondet_int16();
    s_osc_hyst_neg = nondet_bool();

    __CPROVER_assume(hand_osc_state_is_valid());
}

static inline bool blinky_osc_states_coupled(void)
{
    return (s_osc_started == mbd_state_osc_enable_old()) && (s_osc_integrator_q30 == mbd_state_osc_i_old()) &&
           (s_osc_pending_out == mbd_state_osc_pending_out()) && (s_osc_hyst_neg == mbd_state_osc_hyst_is_neg());
}

static inline bool blinky_all_states_coupled(void)
{
    return blinky_led_states_coupled() && blinky_osc_states_coupled();
}

#endif /* BLINKY_STATE_MAP_H */
