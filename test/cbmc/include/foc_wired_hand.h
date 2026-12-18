#ifndef FOC_WIRED_HAND_H
#define FOC_WIRED_HAND_H

/*
 * The hand side of the wired (cone-explicit) step proofs: foc_ctrl_step() cut into the pieces the cone proofs
 * assert, each piece one function made of the real helper calls of foc_ctrl.c, acting on the real s_ctrl.
 *
 * Two users, so that the pieces cannot drift from the real step:
 *   - the cone proofs (foc_wired_harness.h) call the pieces a property depends on, and nothing else;
 *   - foc_20a_hand_glue calls ALL pieces in sequence (hc_step) and compares the result with the real
 *     foc_ctrl_step(), with every helper replaced by an uninterpreted function (stubs/foc_20_glue_uf.c). That proves
 *     that the pieces, composed, are foc_ctrl_step(): same helpers, same arguments, same order, same state.
 *
 * Must be included after "foc_ctrl.c" (s_ctrl, the types).
 */

#include <stdbool.h>

/* ---- input conversion ---------------------------------------------------------------------------------------- */

static q31_t hc_current_in(float x)
{
    static const q31_input_t CURRENT_INPUT = {FOC_CURRENT_TO_Q31, {-FOC_CURRENT_CLAMP, FOC_CURRENT_CLAMP}};

    return q31_from_float(x, &CURRENT_INPUT);
}

static q31_t hc_vdc_in(float x)
{
    static const q31_input_t VDC_INPUT = {FOC_VOLTAGE_TO_Q31, {FOC_VDC_MIN, FOC_VDC_MAX}};

    return q31_from_float(x, &VDC_INPUT);
}

static q31_t hc_speed_ref_in(float x)
{
    static const q31_input_t SPEED_INPUT = {FOC_SPEED_TO_Q31, {-FOC_SPEED_REF_CLAMP, FOC_SPEED_REF_CLAMP}};

    return q31_from_float(x, &SPEED_INPUT);
}

/* ---- speed estimate, start-up generator, angle ------------------------------------------------------------- */

static q31_t hc_speed(const foc_ctrl_in_t *in)
{
    return foc_speed_est_step(&s_ctrl.speed, in->theta_enc);
}

/* the start-up generator sees the latch of the previous sample */
static foc_startup_out_t hc_startup(const foc_ctrl_in_t *in, q31_t speed_ref, q31_t w_est)
{
    const bool enable = (in->enable != 0U);
    const foc_startup_cmd_t startup_cmd = {speed_ref, w_est, in->theta_enc, enable && !s_ctrl.protection.latched};

    return foc_startup_step(&s_ctrl.startup, &startup_cmd);
}

static q31_t hc_angle(const foc_ctrl_in_t *in, const foc_startup_out_t *startup)
{
    return (in->closed_loop != 0U) ? in->theta_enc : startup->angle;
}

/* ---- measured currents, protection ------------------------------------------------------------------------ */

static foc_ab_t hc_clarke(q31_t ia, q31_t ib)
{
    return foc_clarke(ia, ib);
}

static foc_dq_t hc_park(foc_ab_t ab, foc_sincos_t sc)
{
    return foc_park(ab, sc);
}

static bool hc_fault(const foc_ctrl_in_t *in, q31_t id, q31_t iq)
{
    return foc_protection_step(&s_ctrl.protection, in->enable != 0U, foc_over_current(id, iq));
}

static bool hc_active(const foc_ctrl_in_t *in, bool fault)
{
    return (in->enable != 0U) && !fault;
}

/* ---- speed loop, current loops ------------------------------------------------------------------------------ */

static q31_t hc_iq_ref(q31_t speed_ref, q31_t w_est, bool active)
{
    static const foc_pi_config_t SPEED_PI = {FOC_SPEED_KP, FOC_SPEED_KP_SHIFT, FOC_SPEED_KI_TS};
    static const q31_range_t IQ_REF_RANGE = {-FOC_IQ_REF_LIMIT, FOC_IQ_REF_LIMIT};

    return foc_pi_step(&s_ctrl.speed_pi, &SPEED_PI, q31_sub(speed_ref, w_est), IQ_REF_RANGE, active);
}

static q31_t hc_radius(q31_t vdc)
{
    return foc_voltage_circle(vdc);
}

/* d axis of current_loop() in foc_ctrl.c */
static q31_t hc_vd(foc_dq_t i, q31_t w_est, q31_t radius, bool active)
{
    static const foc_pi_config_t CURRENT_PI = {FOC_CURRENT_KP, FOC_CURRENT_KP_SHIFT, FOC_CURRENT_KI_TS};
    const q31_range_t v_range = {q31_neg(radius), radius};
    const q31_t pi_d = foc_pi_step(&s_ctrl.d_pi, &CURRENT_PI, q31_neg(i.d), v_range, active);
    const q31_t ff_d = q31_scale(q31_mul(w_est, i.q), -FOC_K_DECOUPLE_L, 31U);

    return q31_add(pi_d, ff_d);
}

/* q axis of current_loop() in foc_ctrl.c */
static q31_t hc_vq(foc_dq_t i, q31_t iq_ref, q31_t w_est, q31_t radius, bool active)
{
    static const foc_pi_config_t CURRENT_PI = {FOC_CURRENT_KP, FOC_CURRENT_KP_SHIFT, FOC_CURRENT_KI_TS};
    const q31_range_t v_range = {q31_neg(radius), radius};
    const q31_t pi_q = foc_pi_step(&s_ctrl.q_pi, &CURRENT_PI, q31_sub(iq_ref, i.q), v_range, active);
    const q31_t ff_q = q31_add(q31_scale(q31_mul(i.d, w_est), FOC_K_DECOUPLE_L, 31U),
                               q31_scale(w_est, FOC_K_DECOUPLE_PSI, 31U));

    return q31_add(pi_q, ff_q);
}

/* ---- modulation --------------------------------------------------------------------------------------------- */

static foc_dq_t hc_limit(foc_dq_t v_cmd, q31_t radius)
{
    return foc_limit_voltage(v_cmd, radius);
}

static foc_dq_t hc_bus(foc_dq_t v_dq, q31_t radius)
{
    return foc_bus_compensate(v_dq, radius);
}

static foc_ab_t hc_inv_park(foc_dq_t m_dq, foc_sincos_t sc)
{
    return foc_inv_park(m_dq, sc);
}

static foc_abc_t hc_inv_clarke(foc_ab_t m_ab)
{
    return foc_inv_clarke(m_ab);
}

static foc_abc_t hc_inject(foc_abc_t m_abc)
{
    return foc_min_max_inject(m_abc);
}

static foc_abc_t hc_duties(foc_abc_t m, bool active)
{
    return foc_duties(m, active);
}

/* ---- the whole step, as the sequence of the pieces ------------------------------------------------------- */

static void hc_step(const foc_ctrl_in_t *in, foc_ctrl_out_t *out)
{
    const q31_t ia = hc_current_in(in->ia);
    const q31_t ib = hc_current_in(in->ib);
    const q31_t vdc = hc_vdc_in(in->vdc);
    const q31_t speed_ref = hc_speed_ref_in(in->w_ref);
    const q31_t w_est = hc_speed(in);
    const foc_startup_out_t startup = hc_startup(in, speed_ref, w_est);
    const q31_t angle = hc_angle(in, &startup);
    const foc_sincos_t sc = foc_sincos(angle);
    const foc_dq_t i_dq = hc_park(hc_clarke(ia, ib), sc);
    const bool fault = hc_fault(in, i_dq.d, i_dq.q);
    const bool active = hc_active(in, fault);
    const q31_t iq_ref = hc_iq_ref(startup.speed_ref, w_est, active);
    const q31_t radius = hc_radius(vdc);
    foc_dq_t v_cmd;
    foc_dq_t v_dq;
    foc_abc_t duty;

    v_cmd.d = hc_vd(i_dq, w_est, radius, active);
    v_cmd.q = hc_vq(i_dq, iq_ref, w_est, radius, active);
    v_dq = hc_limit(v_cmd, radius);
    duty = hc_duties(hc_inject(hc_inv_clarke(hc_inv_park(hc_bus(v_dq, radius), sc))), active);

    out->duty_a = q31_to_float(duty.a, FOC_Q31_TO_DUTY);
    out->duty_b = q31_to_float(duty.b, FOC_Q31_TO_DUTY);
    out->duty_c = q31_to_float(duty.c, FOC_Q31_TO_DUTY);
    out->id = q31_to_float(i_dq.d, FOC_Q31_TO_CURRENT);
    out->iq = q31_to_float(i_dq.q, FOC_Q31_TO_CURRENT);
    out->w_est = q31_to_float(w_est, FOC_Q31_TO_SPEED);
    out->fault = fault ? 1U : 0U;
}

#endif /* FOC_WIRED_HAND_H */
