/*
 * PMSM field-oriented controller: one call per 50 us sample (ISO C99 / MISRA C:2012 / BARR-C:2018).
 *
 * Implements the interface in model/foc/foc_ctrl_io.h (see doc/foc/controller_interface.md). The controller is
 * single-instance: all state lives in s_ctrl.
 *
 * Per sample: scale the inputs to per unit, run the start-up generator, Clarke and Park, estimate the speed,
 * update the over-current latch, close the speed and current loops with decoupling, limit the voltage to the
 * circle, then inverse Park and Clarke, min-max injection and duties.
 */
#include "foc_ctrl_io.h"

#include <stdbool.h>

#include "foc_modulation.h"
#include "foc_pi.h"
#include "foc_protection.h"
#include "foc_speed.h"
#include "foc_transforms.h"
#include "foc_tuning.h"

typedef struct
{
    foc_startup_t startup;
    foc_speed_est_t speed;
    foc_pi_t speed_pi;
    foc_pi_t d_pi;
    foc_pi_t q_pi;
    foc_protection_t protection;
} foc_ctrl_t;

static foc_ctrl_t s_ctrl;

/* Per-unit measurements, clamped to the range the controller is designed for. */
typedef struct
{
    q31_t ia;
    q31_t ib;
    q31_t vdc;
    q31_t speed_ref;
} foc_measurements_t;

static foc_measurements_t read_measurements(const foc_ctrl_in_t *in)
{
    static const q31_input_t CURRENT_INPUT = {FOC_CURRENT_TO_Q31, {-FOC_CURRENT_CLAMP, FOC_CURRENT_CLAMP}};
    static const q31_input_t VDC_INPUT = {FOC_VOLTAGE_TO_Q31, {FOC_VDC_MIN, FOC_VDC_MAX}};
    static const q31_input_t SPEED_INPUT = {FOC_SPEED_TO_Q31, {-FOC_SPEED_REF_CLAMP, FOC_SPEED_REF_CLAMP}};
    foc_measurements_t m;

    m.ia = q31_from_float(in->ia, &CURRENT_INPUT);
    m.ib = q31_from_float(in->ib, &CURRENT_INPUT);
    m.vdc = q31_from_float(in->vdc, &VDC_INPUT);
    m.speed_ref = q31_from_float(in->w_ref, &SPEED_INPUT);
    return m;
}

/* What the current loops need in one sample. */
typedef struct
{
    foc_dq_t i;   /* measured dq current                     */
    q31_t iq_ref; /* q-current reference from the speed loop */
    q31_t w_est;  /* estimated speed (for the feed-forward)  */
    q31_t radius; /* voltage circle radius = PI output limit */
    bool active;  /* loops enabled                           */
} foc_current_loop_in_t;

/* dq voltage command: PI outputs plus the speed-dependent decoupling feed-forward. */
static foc_dq_t current_loop(const foc_current_loop_in_t *c)
{
    static const foc_pi_config_t CURRENT_PI = {FOC_CURRENT_KP, FOC_CURRENT_KP_SHIFT, FOC_CURRENT_KI_TS};
    const q31_range_t v_range = {q31_neg(c->radius), c->radius};
    const q31_t pi_d = foc_pi_step(&s_ctrl.d_pi, &CURRENT_PI, q31_neg(c->i.d), v_range, c->active);
    const q31_t pi_q = foc_pi_step(&s_ctrl.q_pi, &CURRENT_PI, q31_sub(c->iq_ref, c->i.q), v_range, c->active);
    const q31_t ff_d = q31_scale(q31_mul(c->w_est, c->i.q), -FOC_K_DECOUPLE_L, 31U);
    const q31_t ff_q = q31_add(q31_scale(q31_mul(c->i.d, c->w_est), FOC_K_DECOUPLE_L, 31U),
                               q31_scale(c->w_est, FOC_K_DECOUPLE_PSI, 31U));
    foc_dq_t v;

    v.d = q31_add(pi_d, ff_d);
    v.q = q31_add(pi_q, ff_q);
    return v;
}

void foc_ctrl_init(void)
{
    foc_startup_init(&s_ctrl.startup);
    foc_speed_est_init(&s_ctrl.speed);
    foc_pi_init(&s_ctrl.speed_pi);
    foc_pi_init(&s_ctrl.d_pi);
    foc_pi_init(&s_ctrl.q_pi);
    foc_protection_init(&s_ctrl.protection);
}

void foc_ctrl_step(const foc_ctrl_in_t *in, foc_ctrl_out_t *out)
{
    static const foc_pi_config_t SPEED_PI = {FOC_SPEED_KP, FOC_SPEED_KP_SHIFT, FOC_SPEED_KI_TS};
    static const q31_range_t IQ_REF_RANGE = {-FOC_IQ_REF_LIMIT, FOC_IQ_REF_LIMIT};
    const bool enable = (in->enable != 0U);
    const foc_measurements_t meas = read_measurements(in);

    /* the estimate keeps tracking the encoder while disabled; it is the ramp's starting point (flying restart) */
    const q31_t w_est = foc_speed_est_step(&s_ctrl.speed, in->theta_enc);

    /* the start-up generator sees the latch of the previous sample, so it is reset one sample after a fault */
    const foc_startup_cmd_t startup_cmd = {meas.speed_ref, w_est, in->theta_enc, enable && !s_ctrl.protection.latched};
    const foc_startup_out_t startup = foc_startup_step(&s_ctrl.startup, &startup_cmd);
    const q31_t angle = (in->closed_loop != 0U) ? in->theta_enc : startup.angle;
    const foc_sincos_t sc = foc_sincos(angle);

    const foc_dq_t i_dq = foc_park(foc_clarke(meas.ia, meas.ib), sc);

    const bool fault = foc_protection_step(&s_ctrl.protection, enable, foc_over_current(i_dq.d, i_dq.q));
    const bool active = enable && !fault;

    const q31_t iq_ref =
        foc_pi_step(&s_ctrl.speed_pi, &SPEED_PI, q31_sub(startup.speed_ref, w_est), IQ_REF_RANGE, active);
    const q31_t radius = foc_voltage_circle(meas.vdc);
    foc_current_loop_in_t loop_in;
    loop_in.i = i_dq;
    loop_in.iq_ref = iq_ref;
    loop_in.w_est = w_est;
    loop_in.radius = radius;
    loop_in.active = active;
    const foc_dq_t v_cmd = current_loop(&loop_in);

    const foc_dq_t v_dq = foc_limit_voltage(v_cmd, radius);
    const foc_ab_t m_ab = foc_inv_park(foc_bus_compensate(v_dq, radius), sc);
    const foc_abc_t duty = foc_duties(foc_min_max_inject(foc_inv_clarke(m_ab)), active);

    out->duty_a = q31_to_float(duty.a, FOC_Q31_TO_DUTY);
    out->duty_b = q31_to_float(duty.b, FOC_Q31_TO_DUTY);
    out->duty_c = q31_to_float(duty.c, FOC_Q31_TO_DUTY);
    out->id = q31_to_float(i_dq.d, FOC_Q31_TO_CURRENT);
    out->iq = q31_to_float(i_dq.q, FOC_Q31_TO_CURRENT);
    out->w_est = q31_to_float(w_est, FOC_Q31_TO_SPEED);
    out->fault = fault ? 1U : 0U;
}

int foc_ctrl_n_inputs(void)
{
    return FOC_CTRL_N_INPUTS;
}

int foc_ctrl_n_outputs(void)
{
    return FOC_CTRL_N_OUTPUTS;
}
