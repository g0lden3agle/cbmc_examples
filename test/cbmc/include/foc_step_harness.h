#ifndef FOC_STEP_HARNESS_H
#define FOC_STEP_HARNESS_H

/*
 * Shared body of the foc_1x_step_* and foc_20_master_inductive proofs: the
 * induction step of the hand-code / X2C bisimulation.
 *
 * Starting from ANY hand-code state and ANY model state coupled to it
 * (foc_state_map.h), with ANY in-contract input sample, one foc_ctrl_step() and
 * one X2C_Update() produce outputs that are bit-identical and post-states that
 * are coupled again. Together with foc_01_init (the power-on states are
 * coupled) this proves by induction that the two controllers agree on every
 * output at every step, for every input sequence meeting the contract.
 *
 * The step proofs split the conclusion by subsystem: each one asserts only the
 * outputs and registers selected by the FOC_CHECK_* switches below (the
 * assumptions are always the full invariant), so CBMC slices away the rest.
 *
 * A proof harness defines the FOC_CHECK_* it needs, then includes this file.
 */

#include <assert.h>

#include "foc_ctrl.c"

#include "foc_contract.h"
#include "foc_state_map.h"

#ifndef FOC_CHECK_MODES
#define FOC_CHECK_MODES 0 /* fault output, over-current latch, start-up generator registers */
#endif
#ifndef FOC_CHECK_FAULT
#define FOC_CHECK_FAULT 0 /* fault output and over-current latch only (a part of FOC_CHECK_MODES) */
#endif
#ifndef FOC_CHECK_STARTUP
#define FOC_CHECK_STARTUP 0 /* start-up generator registers only (a part of FOC_CHECK_MODES) */
#endif
#ifndef FOC_CHECK_IDQ
#define FOC_CHECK_IDQ 0 /* id, iq outputs only (a part of FOC_CHECK_CURRENT) */
#endif
#ifndef FOC_CHECK_SPEED
#define FOC_CHECK_SPEED 0 /* w_est output, speed estimate and speed-PI registers */
#endif
#ifndef FOC_CHECK_CURRENT
#define FOC_CHECK_CURRENT 0 /* id, iq outputs, d/q PI registers */
#endif
#ifndef FOC_CHECK_DUTY
#define FOC_CHECK_DUTY 0 /* the three duty outputs */
#endif

void harness(void)
{
    const foc_ctrl_in_t in = nondet_foc_ctrl_in();
    foc_ctrl_out_t mbd;
    foc_ctrl_out_t hand;
    mbd_foc_state_t mbd_post;

    /* any coupled pre-state */
    mbd_foc_init();
    foc_ctrl_init();
    hand_foc_set_nondet_state();
    mbd_foc_set_coupled_state();

    /* one step of each */
    mbd_foc_step(&in, &mbd);
    foc_ctrl_step(&in, &hand);

    mbd_foc_get_state(&mbd_post);

#if FOC_CHECK_MODES
    assert(mbd.fault == hand.fault);
    assert(foc_protection_coupled(&mbd_post));
    assert(foc_startup_coupled(&mbd_post));
#endif

#if FOC_CHECK_FAULT
    assert(mbd.fault == hand.fault);
    assert(foc_protection_coupled(&mbd_post));
#endif

#if FOC_CHECK_STARTUP
    assert(foc_startup_coupled(&mbd_post));
#endif

#if FOC_CHECK_IDQ
    assert(foc_float_same(mbd.id, hand.id));
    assert(foc_float_same(mbd.iq, hand.iq));
#endif

#if FOC_CHECK_SPEED
    assert(foc_float_same(mbd.w_est, hand.w_est));
    assert(foc_speed_coupled(&mbd_post));
    assert(foc_speed_pi_coupled(&mbd_post));
#endif

#if FOC_CHECK_CURRENT
    assert(foc_float_same(mbd.id, hand.id));
    assert(foc_float_same(mbd.iq, hand.iq));
    assert(foc_current_pi_coupled(&mbd_post));
#endif

#if FOC_CHECK_DUTY
    assert(foc_float_same(mbd.duty_a, hand.duty_a));
    assert(foc_float_same(mbd.duty_b, hand.duty_b));
    assert(foc_float_same(mbd.duty_c, hand.duty_c));
#endif
}

#endif /* FOC_STEP_HARNESS_H */
