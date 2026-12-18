#ifndef FOC_WIRED_HARNESS_H
#define FOC_WIRED_HARNESS_H

/*
 * Wired (cone-explicit) induction-step harnesses: foc_10a / 10b / 10c.
 *
 * foc_step_harness.h runs the WHOLE hand step and the whole X2C_Update() and lets CBMC slice. With the
 * multiplication abstraction (stubs/foc_mul_uf.c) that does not shrink the formula: every product of the step is a
 * call of the same memo table, so the table, and with it every call site, is in the cone of every property. Here the
 * two sides run only the statements the asserted property depends on:
 *
 *   hand:  the lines of foc_ctrl_step() (foc_ctrl.c) it depends on, in the same order, on the real s_ctrl;
 *   model: the X2C_Update_1() block updates it depends on, in X2C_Update_1()'s order (blocks of the cone only;
 *          the cone follows the input pointers of the generated X2C.c).
 *
 * Soundness of the restriction: a block update only reads the outputs of blocks wired to its inputs and its own state,
 * and the property reads only the blocks listed, so skipping the other blocks changes no value the property reads.
 * What must be checked by reading is that the list below is closed under "input wiring" and in update order; it is
 * a transcription (bench/foc_wired_native.sh runs these same harnesses natively, with random in-contract inputs and
 * random coupled states, against the real code and reports any assertion failure, as an independent check of the
 * transcription).
 *
 *   FOC_WIRED_STARTUP: start-up generator registers coupled after the step.
 *   FOC_WIRED_IDQ:     measured id, iq (Q31 and float outputs) equal.
 *   FOC_WIRED_CLARKE:  ia, ib conversion and Clarke: alpha and beta equal.
 *   FOC_WIRED_TRIG:    angle selection, sin and cos equal.
 *   FOC_WIRED_PARK:    Park and the id / iq conversion, for ANY (alpha, beta, sin, cos) shared by both sides (cut).
 *                      CLARKE, TRIG and PARK together are the cone of FOC_WIRED_IDQ, which as one formula is too big.
 *   FOC_WIRED_FAULT:   fault output and latch, for ANY (id, iq) shared by both sides (cut: composed with FOC_WIRED_IDQ
 *                      it gives the fault of the real step).
 */

#include <assert.h>

#include "foc_ctrl.c"

#include "foc_contract.h"
#include "foc_state_map.h"

#include "X2C.h"

#define M (x2cModel.blocks)

/* inports, as mbd_foc_step() writes them */
static void wired_set_inports(const foc_ctrl_in_t *in)
{
    x2cModel.inports.bia = in->ia;
    x2cModel.inports.bib = in->ib;
    x2cModel.inports.bvdc = in->vdc;
    x2cModel.inports.bw_ref = in->w_ref;
    x2cModel.inports.btheta_enc = in->theta_enc;
    x2cModel.inports.benable = in->enable != 0u;
    x2cModel.inports.bclosed_loop = in->closed_loop != 0u;
}

#if defined(FOC_WIRED_STARTUP) || defined(FOC_WIRED_IDQ) || defined(FOC_WIRED_TRIG)
/* model: speed estimate and start-up generator (the blocks of sspeed, sangle, and the latch -> active_prev chain) */
static void wired_model_startup(void)
{
    LoopBreaker_Bool_Update(&M.sprot.bfault_prev);
    Delay_Bool_Update(&M.sspeed.bstarted);
    Real2Int_Float32_FiP32_Update(&M.sinp.bw_ref_q);
    TypeConv_Bool_FiP32_Update(&M.sspeed.bstarted_q);
    Saturation_FiP32_Update(&M.sinp.bw_ref_s);
    Delay_FiP32_Update(&M.sspeed.btheta_z);
    uSub_FiP32_Update(&M.sspeed.bdtheta);
    AutoSwitch_FiP32_Update(&M.sspeed.bdtheta_ok);
    Gain_FiP32_Update(&M.sspeed.bw_raw);
    PT1_FiP32_Update(&M.sspeed.bw_est);
    Not_Bool_Update(&M.sprot.bnfault_prev);
    And_Bool_Update(&M.sprot.bactive_prev);
    RateLimiter_FiP32_Update(&M.sangle.bw_ref_rl);
    uI_FiP32_Update(&M.sangle.btheta_ol);
}

/* hand: the same part of foc_ctrl_step(); returns the angle selected by closed_loop */
static q31_t wired_hand_startup(const foc_ctrl_in_t *in)
{
    static const q31_input_t SPEED_INPUT = {FOC_SPEED_TO_Q31, {-FOC_SPEED_REF_CLAMP, FOC_SPEED_REF_CLAMP}};
    const bool enable = (in->enable != 0U);
    const q31_t speed_ref = q31_from_float(in->w_ref, &SPEED_INPUT);
    const q31_t w_est = foc_speed_est_step(&s_ctrl.speed, in->theta_enc);
    const foc_startup_cmd_t startup_cmd = {speed_ref, w_est, in->theta_enc, enable && !s_ctrl.protection.latched};
    const foc_startup_out_t startup = foc_startup_step(&s_ctrl.startup, &startup_cmd);

    return (in->closed_loop != 0U) ? in->theta_enc : startup.angle;
}
#endif

void harness(void)
{
    const foc_ctrl_in_t in = nondet_foc_ctrl_in();
    mbd_foc_state_t post;

    mbd_foc_init();
    foc_ctrl_init();
    hand_foc_set_nondet_state();
    mbd_foc_set_coupled_state();
    wired_set_inports(&in);

#ifdef FOC_WIRED_STARTUP
    wired_model_startup();
    (void)wired_hand_startup(&in);
    mbd_foc_get_state(&post);
    assert(foc_startup_coupled(&post));
#endif

#ifdef FOC_WIRED_IDQ
    {
        static const q31_input_t CURRENT_INPUT = {FOC_CURRENT_TO_Q31, {-FOC_CURRENT_CLAMP, FOC_CURRENT_CLAMP}};
        const q31_t ia = q31_from_float(in.ia, &CURRENT_INPUT);
        const q31_t ib = q31_from_float(in.ib, &CURRENT_INPUT);
        const q31_t angle = wired_hand_startup(&in);
        const foc_sincos_t sc = foc_sincos(angle);
        const foc_dq_t i_dq = foc_park(foc_clarke(ia, ib), sc);
        const float hand_id = q31_to_float(i_dq.d, FOC_Q31_TO_CURRENT);
        const float hand_iq = q31_to_float(i_dq.q, FOC_Q31_TO_CURRENT);

        wired_model_startup();
        Real2Int_Float32_FiP32_Update(&M.sinp.bib_q);
        TypeConv_Bool_FiP32_Update(&M.sinp.bclosed_loop_q);
        Saturation_FiP32_Update(&M.sinp.bib_s);
        Gain_FiP32_Update(&M.sclarke.bib_k);
        Real2Int_Float32_FiP32_Update(&M.sinp.bia_q);
        Saturation_FiP32_Update(&M.sinp.bia_s);
        Gain_FiP32_Update(&M.sclarke.bia_k);
        Add_FiP32_Update(&M.sclarke.bi_beta);
        AutoSwitch_FiP32_Update(&M.sangle.btheta);
        Cos_FiP32_Update(&M.spark.bcos);
        Sin_FiP32_Update(&M.spark.bsin);
        Mult_FiP32_Update(&M.spark.ba_c);
        Mult_FiP32_Update(&M.spark.ba_s);
        Mult_FiP32_Update(&M.spark.bb_c);
        Mult_FiP32_Update(&M.spark.bb_s);
        Add_FiP32_Update(&M.spark.bid);
        Sub_FiP32_Update(&M.spark.biq);
        Int2Real_FiP32_Float32_Update(&M.bid_f);
        Int2Real_FiP32_Float32_Update(&M.biq_f);

        assert(M.spark.bid.Out == i_dq.d);
        assert(M.spark.biq.Out == i_dq.q);
        assert(foc_float_same(M.bid_f.Out, hand_id));
        assert(foc_float_same(M.biq_f.Out, hand_iq));
    }
#endif

#ifdef FOC_WIRED_CLARKE
    {
        static const q31_input_t CURRENT_INPUT = {FOC_CURRENT_TO_Q31, {-FOC_CURRENT_CLAMP, FOC_CURRENT_CLAMP}};
        const q31_t ia = q31_from_float(in.ia, &CURRENT_INPUT);
        const q31_t ib = q31_from_float(in.ib, &CURRENT_INPUT);
        const foc_ab_t ab = foc_clarke(ia, ib);

        Real2Int_Float32_FiP32_Update(&M.sinp.bib_q);
        Saturation_FiP32_Update(&M.sinp.bib_s);
        Gain_FiP32_Update(&M.sclarke.bib_k);
        Real2Int_Float32_FiP32_Update(&M.sinp.bia_q);
        Saturation_FiP32_Update(&M.sinp.bia_s);
        Gain_FiP32_Update(&M.sclarke.bia_k);
        Add_FiP32_Update(&M.sclarke.bi_beta);

        assert(M.sinp.bia_s.Out == ab.alpha); /* the model feeds alpha = ia straight into the Park products */
        assert(M.sclarke.bi_beta.Out == ab.beta);
    }
#endif

#ifdef FOC_WIRED_TRIG
    {
        const q31_t angle = wired_hand_startup(&in);
        const foc_sincos_t sc = foc_sincos(angle);

        wired_model_startup();
        TypeConv_Bool_FiP32_Update(&M.sinp.bclosed_loop_q);
        AutoSwitch_FiP32_Update(&M.sangle.btheta);
        Cos_FiP32_Update(&M.spark.bcos);
        Sin_FiP32_Update(&M.spark.bsin);

        assert(M.sangle.btheta.Out == angle);
        assert(M.spark.bsin.Out == sc.sin);
        assert(M.spark.bcos.Out == sc.cos);
    }
#endif

#ifdef FOC_WIRED_PARK
    {
        const q31_t alpha = nondet_int32();
        const q31_t beta = nondet_int32();
        const foc_sincos_t sc = {nondet_int32(), nondet_int32()};
        foc_ab_t ab;
        foc_dq_t i_dq;

        /* Any int32 values, INT32_MIN included. The generated Mult rewrites an INT32_MIN input in place (to -INT32_MAX);
         * the hand code fixes it up locally. Every later reader of these signals in the step is another Mult
         * (the inverse Park), which applies the same fix-up, so the two agree on every product either way. */
        ab.alpha = alpha;
        ab.beta = beta;
        i_dq = foc_park(ab, sc);

        M.sinp.bia_s.Out = alpha;
        M.sclarke.bi_beta.Out = beta;
        M.spark.bsin.Out = sc.sin;
        M.spark.bcos.Out = sc.cos;
        Mult_FiP32_Update(&M.spark.ba_c);
        Mult_FiP32_Update(&M.spark.ba_s);
        Mult_FiP32_Update(&M.spark.bb_c);
        Mult_FiP32_Update(&M.spark.bb_s);
        Add_FiP32_Update(&M.spark.bid);
        Sub_FiP32_Update(&M.spark.biq);
        Int2Real_FiP32_Float32_Update(&M.bid_f);
        Int2Real_FiP32_Float32_Update(&M.biq_f);

        assert(M.spark.bid.Out == i_dq.d);
        assert(M.spark.biq.Out == i_dq.q);
        assert(foc_float_same(M.bid_f.Out, q31_to_float(i_dq.d, FOC_Q31_TO_CURRENT)));
        assert(foc_float_same(M.biq_f.Out, q31_to_float(i_dq.q, FOC_Q31_TO_CURRENT)));
    }
#endif

#ifdef FOC_WIRED_FAULT
    {
        const q31_t id = nondet_int32();
        const q31_t iq = nondet_int32();
        const bool enable = (in.enable != 0U);
        bool fault;

        /* the one value the generated L2Norm cannot take (its int64 sum of squares overflows for both INT32_MIN): id
         * and iq are outputs of Add_FiP32 / Sub_FiP32 (spark.bid, spark.biq), which saturate to +-INT32_MAX
         * (foc_02i asserts q31_add, q31_sub and the model's Add / Sub never return INT32_MIN) */
        __CPROVER_assume((id != INT32_MIN) && (iq != INT32_MIN));
        fault = foc_protection_step(&s_ctrl.protection, enable, foc_over_current(id, iq));

        /* any (id, iq) the model's park outputs could carry: the inputs of i_mag */
        M.spark.bid.Out = id;
        M.spark.biq.Out = iq;
        LoopBreaker_Bool_Update(&M.sprot.bfault_prev);
        L2Norm_FiP32_Update(&M.sprot.bi_mag);
        AutoSwitch_FiP32_Update(&M.sprot.bover_q);
        TypeConv_FiP32_Bool_Update(&M.sprot.bover);
        Or_Bool_Update(&M.sprot.bover_or_latched);
        And_Bool_Update(&M.sprot.bfault);
        mbd_foc_get_state(&post);

        assert(M.sprot.bfault.Out == fault);
        assert(foc_protection_coupled(&post));
    }
#endif
}

#endif /* FOC_WIRED_HARNESS_H */
