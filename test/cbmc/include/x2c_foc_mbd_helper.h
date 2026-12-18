#ifndef X2C_FOC_MBD_HELPER_H
#define X2C_FOC_MBD_HELPER_H

/*
 * Proof-side access to the X2C-generated FOC controller (mbd/foc/generated).
 *
 * mbd_foc_init()/mbd_foc_step() drive the generated model exactly like
 * model/foc/controller_port_mbd.c, under names that do not collide with the
 * hand code's foc_ctrl_* functions.
 *
 * mbd_foc_state_t is the generated model's complete inter-step state, decoded
 * into plain values (test/cbmc/include/foc_state_map.h maps it onto the hand
 * code). Every other block field is a constant parameter, or is overwritten
 * before it is read in each X2C_Update (the AutoSwitch Status pointers are
 * always reassigned: all thresholds are equal and the selectors are integers).
 * Inter-step state:
 *   - the LoopBreaker's *source* sprot.bfault.Out (the LoopBreaker copies it
 *     first in every X2C_Update);
 *   - speed estimate: Delay (theta_z.In_old), Delay_Bool (started.In_old), PT1 (in_old, Out);
 *   - start-up generator: RateLimiter (Out, enable_old), uI (i_old, enable_old);
 *   - the three PILimit blocks (i_old, enable_old).
 */

#include <stdbool.h>
#include <stdint.h>

#include "foc_ctrl_io.h"

typedef struct
{
    bool fault;         /* sprot/fault Out (read next step through the LoopBreaker)  */
    bool primed;        /* sspeed/started In_old                                      */
    int32_t theta_prev; /* sspeed/theta_z In_old                                      */
    int32_t raw_prev;   /* sspeed/w_est (PT1) in_old                                  */
    int32_t speed;      /* sspeed/w_est (PT1) Out                                     */
    int32_t ramp;       /* sangle/w_ref_rl Out                                        */
    bool rl_enable_old; /* sangle/w_ref_rl enable_old                                 */
    bool ol_enable_old; /* sangle/theta_ol (uI) enable_old                            */
    int64_t phase;      /* sangle/theta_ol (uI) i_old                                 */
    int64_t speed_i;    /* scurr/sw/pi i_old                                          */
    bool speed_en;      /* scurr/sw/pi enable_old                                     */
    int64_t d_i;        /* scurr/pi_d i_old                                           */
    bool d_en;          /* scurr/pi_d enable_old                                      */
    int64_t q_i;        /* scurr/pi_q i_old                                           */
    bool q_en;          /* scurr/pi_q enable_old                                      */
} mbd_foc_state_t;

void mbd_foc_init(void);
void mbd_foc_step(const foc_ctrl_in_t *in, foc_ctrl_out_t *out);

/* Overwrite the generated model's inter-step state (call after mbd_foc_init()). */
void mbd_foc_set_state(const mbd_foc_state_t *s);

/* Decode the generated model's inter-step state. */
void mbd_foc_get_state(mbd_foc_state_t *s);

#endif /* X2C_FOC_MBD_HELPER_H */
