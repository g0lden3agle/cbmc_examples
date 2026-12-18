/*
 * foc_20a_hand_glue: the transcription gap on the hand side.
 *
 * The cone proofs (foc_10* .. foc_15*) run the pieces hc_*() of include/foc_wired_hand.h, not foc_ctrl_step(). Here the
 * real foc_ctrl_step() and the sequence of all pieces (hc_step) start from the same arbitrary state and the same
 * input, with every helper replaced by a deterministic uninterpreted function (stubs/foc_20_glue_uf.c: result and new
 * state are functions of the arguments and of the state read). Outputs and the whole of s_ctrl must be equal.
 * Together: foc_ctrl_step() = the composition of the pieces the cone proofs establish, for any behaviour of the helpers.
 */
#include <assert.h>

#include "foc_ctrl.c"

#include "foc_wired_hand.h"

float nondet_float(void);
int32_t nondet_int32(void);
int64_t nondet_int64(void);
uint8_t nondet_uint8(void);
_Bool nondet_bool(void);

static uint32_t fbits(float f)
{
    union
    {
        float f;
        uint32_t u;
    } x;

    x.f = f;
    return x.u;
}

void harness(void)
{
    foc_ctrl_in_t in;
    foc_ctrl_out_t real;
    foc_ctrl_out_t pieces;
    foc_ctrl_t s0;
    foc_ctrl_t s1;

    in.ia = nondet_float();
    in.ib = nondet_float();
    in.vdc = nondet_float();
    in.w_ref = nondet_float();
    in.theta_enc = nondet_int32();
    in.enable = nondet_uint8();
    in.closed_loop = nondet_uint8();

    s_ctrl.startup.ramp = nondet_int32();
    s_ctrl.startup.phase = (uint64_t)nondet_int64();
    s_ctrl.startup.running = nondet_bool();
    s_ctrl.speed.theta_prev = nondet_int32();
    s_ctrl.speed.primed = nondet_bool();
    s_ctrl.speed.raw_prev = nondet_int32();
    s_ctrl.speed.speed = nondet_int32();
    s_ctrl.speed_pi.integral = nondet_int64();
    s_ctrl.d_pi.integral = nondet_int64();
    s_ctrl.q_pi.integral = nondet_int64();
    s_ctrl.protection.latched = nondet_bool();
    s0 = s_ctrl;

    foc_ctrl_step(&in, &real);
    s1 = s_ctrl;

    s_ctrl = s0;
    hc_step(&in, &pieces);

    assert(fbits(real.duty_a) == fbits(pieces.duty_a));
    assert(fbits(real.duty_b) == fbits(pieces.duty_b));
    assert(fbits(real.duty_c) == fbits(pieces.duty_c));
    assert(fbits(real.id) == fbits(pieces.id));
    assert(fbits(real.iq) == fbits(pieces.iq));
    assert(fbits(real.w_est) == fbits(pieces.w_est));
    assert(real.fault == pieces.fault);

    assert(s1.startup.ramp == s_ctrl.startup.ramp);
    assert(s1.startup.phase == s_ctrl.startup.phase);
    assert(s1.startup.running == s_ctrl.startup.running);
    assert(s1.speed.theta_prev == s_ctrl.speed.theta_prev);
    assert(s1.speed.primed == s_ctrl.speed.primed);
    assert(s1.speed.raw_prev == s_ctrl.speed.raw_prev);
    assert(s1.speed.speed == s_ctrl.speed.speed);
    assert(s1.speed_pi.integral == s_ctrl.speed_pi.integral);
    assert(s1.d_pi.integral == s_ctrl.d_pi.integral);
    assert(s1.q_pi.integral == s_ctrl.q_pi.integral);
    assert(s1.protection.latched == s_ctrl.protection.latched);
}
