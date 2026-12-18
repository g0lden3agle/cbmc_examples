/*
 * Block-level equivalence of the two stateful filters, driven through the
 * generated model's own blocks (their parameters and wiring), for any state
 * and any input:
 *
 *   speed estimate: model Delay_Bool / TypeConv / Delay / uSub / AutoSwitch /
 *       Gain / PT1 chain  vs  foc_speed_est_step()   (the PT1)
 *   start-up generator: RateLimiter_FiP32 + uI_FiP32 (enable and Init wired as
 *       in the model)  vs  foc_startup_step()         (the RateLimiter incl. its
 *       Init / flying-restart edge, enable on/off)
 *
 * The blocks are called in the order of X2C_Update_1(). The state coupling is
 * the one of foc_state_map.h (RateLimiter and uI enable_old == running).
 */
#include <assert.h>
#include <stdbool.h>

#include "X2C.h"
#include "foc_speed.h"
#include "x2c_foc_mbd_helper.h"

int64_t nondet_int64(void);
int32_t nondet_int32(void);
_Bool nondet_bool(void);

#define M (x2cModel.blocks)

static void nondet_model_state(mbd_foc_state_t *s)
{
    s->fault = nondet_bool();
    s->primed = nondet_bool();
    s->theta_prev = nondet_int32();
    s->raw_prev = nondet_int32();
    s->speed = nondet_int32();
    s->ramp = nondet_int32();
    s->rl_enable_old = nondet_bool();
    s->ol_enable_old = nondet_bool();
    s->phase = nondet_int64();
    s->speed_i = nondet_int64();
    s->speed_en = nondet_bool();
    s->d_i = nondet_int64();
    s->d_en = nondet_bool();
    s->q_i = nondet_int64();
    s->q_en = nondet_bool();
}

void harness(void)
{
    mbd_foc_state_t s;
    mbd_foc_state_t post;

    mbd_foc_init();
    nondet_model_state(&s);

    /* ---- speed estimate: any state, any encoder angle ---- */
    {
        foc_speed_est_t e;
        const int32_t theta = nondet_int32();
        q31_t w;

        e.theta_prev = s.theta_prev;
        e.primed = s.primed;
        e.raw_prev = s.raw_prev;
        e.speed = s.speed;
        mbd_foc_set_state(&s);

        x2cModel.inports.btheta_enc = theta;
        Delay_Bool_Update(&M.sspeed.bstarted);
        TypeConv_Bool_FiP32_Update(&M.sspeed.bstarted_q);
        Delay_FiP32_Update(&M.sspeed.btheta_z);
        uSub_FiP32_Update(&M.sspeed.bdtheta);
        AutoSwitch_FiP32_Update(&M.sspeed.bdtheta_ok);
        Gain_FiP32_Update(&M.sspeed.bw_raw);
        PT1_FiP32_Update(&M.sspeed.bw_est);

        w = foc_speed_est_step(&e, theta);

        mbd_foc_get_state(&post);
        assert(M.sspeed.bw_est.Out == w);
        assert(post.primed == e.primed);
        assert(post.theta_prev == e.theta_prev);
        assert(post.raw_prev == e.raw_prev);
        assert(post.speed == e.speed);
    }

    /* ---- start-up generator: any state, any command ---- */
    {
        foc_startup_t st;
        foc_startup_cmd_t cmd;
        foc_startup_out_t out;

        mbd_foc_init();
        s.rl_enable_old = s.ol_enable_old;
        st.ramp = s.ramp;
        st.phase = (uint64_t)s.phase;
        st.running = s.rl_enable_old;
        mbd_foc_set_state(&s);

        cmd.speed_ref = nondet_int32();
        cmd.speed_start = nondet_int32();
        cmd.theta_start = nondet_int32();
        cmd.active = nondet_bool();

        M.sinp.bw_ref_s.Out = cmd.speed_ref;
        M.sspeed.bw_est.Out = cmd.speed_start;
        x2cModel.inports.btheta_enc = cmd.theta_start;
        M.sprot.bactive_prev.Out = cmd.active;
        RateLimiter_FiP32_Update(&M.sangle.bw_ref_rl);
        uI_FiP32_Update(&M.sangle.btheta_ol);

        out = foc_startup_step(&st, &cmd);

        mbd_foc_get_state(&post);
        assert(M.sangle.bw_ref_rl.Out == out.speed_ref);
        assert(M.sangle.btheta_ol.Out == out.angle);
        assert(post.rl_enable_old == st.running);
        assert(post.ol_enable_old == st.running);
        assert(post.ramp == st.ramp);
        assert(post.phase == (int64_t)st.phase);
    }
}
