/*
 * Two-state attitude EKF with sequential, gated accelerometer updates (ISO C99).
 */
#include "uav_attitude_ekf.h"

#include <math.h>
#include <stdbool.h>

#include "uav_ctrl_io.h"
#include "uav_math.h"
#include "uav_tuning.h"

/* Mean and covariance being refined during one cycle. */
typedef struct
{
    float phi;
    float theta;
    float p11;
    float p12;
    float p22;
} ekf_belief_t;

/* Linearised model of one accelerometer axis at the propagated state. */
typedef struct
{
    float h;       /* predicted measurement h(x-)             */
    float c_phi;   /* dh/dphi                                 */
    float c_theta; /* dh/dtheta                               */
    float r;       /* measurement variance                    */
} ekf_axis_model_t;

/* Innovation of one scalar update: residual, P C^T and its variance S. */
typedef struct
{
    float res;
    float m1; /* (P C^T)_1 */
    float m2; /* (P C^T)_2 */
    float s;  /* C P C^T + R */
} ekf_innovation_t;

/* Linearised measurement models of all three accelerometer axes. */
typedef struct
{
    ekf_axis_model_t x;
    ekf_axis_model_t y;
    ekf_axis_model_t z;
} ekf_accel_model_t;

void uav_ekf_init(uav_attitude_ekf_t *ekf)
{
    ekf->phi = 0.0f;
    ekf->theta = 0.0f;
    ekf->p11 = 0.0f;
    ekf->p12 = 0.0f;
    ekf->p22 = 0.0f;
    ekf->accept_x = false;
    ekf->accept_y = false;
    ekf->accept_z = false;
}

/* Starting belief: last estimate, or the accelerometer tilt on the first cycle. */
static ekf_belief_t start_belief(const uav_attitude_ekf_t *ekf, const uav_ekf_input_t *in, bool first)
{
    static const uav_limits_t unit = {-1.0f, 1.0f};
    ekf_belief_t b;

    if (first)
    {
        b.phi = atan2f(-in->ay, -in->az);
        b.theta = asinf(uav_clamp(in->ax * UAV_INV_GRAVITY, unit));
        b.p11 = EKF_P0;
        b.p12 = 0.0f;
        b.p22 = EKF_P0;
    }
    else
    {
        b.phi = ekf->phi;
        b.theta = ekf->theta;
        b.p11 = ekf->p11;
        b.p12 = ekf->p12;
        b.p22 = ekf->p22;
    }

    return b;
}

/* Euler step of (8.21) and of P' = A P + P A^T + G Q G^T + Q_attitude. */
static void propagate(ekf_belief_t *b, const uav_ekf_input_t *in)
{
    const float sin_phi = sinf(b->phi);
    const float cos_phi = cosf(b->phi);
    const float sin_theta = sinf(b->theta);
    const float cos_theta = cosf(b->theta);
    const float tan_theta = uav_safe_div(sin_theta, cos_theta);

    const float qs_rc = (in->q * sin_phi) + (in->r * cos_phi);
    const float qc_rs = (in->q * cos_phi) - (in->r * sin_phi);

    /* state derivative f(x, u) */
    const float phi_dot = in->p + (qs_rc * tan_theta);
    const float theta_dot = qc_rs;

    /* Jacobian A = df/dx (a22 = 0) */
    const float a11 = qc_rs * tan_theta;
    const float a12 = uav_safe_div(qs_rc, cos_theta * cos_theta);
    const float a21 = -qs_rc;

    const float p11_dot =
        ((((a11 * b->p11) + (a12 * b->p12)) * 2.0f) + (((tan_theta * tan_theta) + 1.0f) * EKF_GYRO_VAR)) + EKF_Q;
    const float p12_dot = ((a11 * b->p12) + (a12 * b->p22)) + (a21 * b->p11);
    const float p22_dot = ((a21 * b->p12) * 2.0f) + EKF_Q_THETA;

    b->p11 = b->p11 + (p11_dot * UAV_CTRL_TS);
    b->p12 = b->p12 + (p12_dot * UAV_CTRL_TS);
    b->p22 = b->p22 + (p22_dot * UAV_CTRL_TS);
    b->phi = b->phi + (phi_dot * UAV_CTRL_TS);
    b->theta = b->theta + (theta_dot * UAV_CTRL_TS);
}

/* Accelerometer model h(x) = specific force (8.22) and its Jacobian at (phi, theta). */
static ekf_accel_model_t accel_model(const ekf_belief_t *at, const uav_ekf_input_t *in)
{
    const float sin_phi = sinf(at->phi);
    const float cos_phi = cosf(at->phi);
    const float sin_theta = sinf(at->theta);
    const float cos_theta = cosf(at->theta);

    const float qv = in->q * in->va;
    const float pv = in->p * in->va;
    const float rv = in->r * in->va;
    const float qv_g = qv + UAV_GRAVITY;
    const float g_sp_ct = (sin_phi * cos_theta) * UAV_GRAVITY;
    const float g_cp_ct = (cos_phi * cos_theta) * UAV_GRAVITY;

    ekf_accel_model_t m;

    m.x.h = qv_g * sin_theta;
    m.x.c_phi = 0.0f; /* a_x does not depend on roll */
    m.x.c_theta = qv_g * cos_theta;
    m.x.r = EKF_R_ACCEL_X;

    m.y.h = ((rv * cos_theta) - (pv * sin_theta)) - g_sp_ct;
    m.y.c_phi = -g_cp_ct;
    m.y.c_theta = ((-(rv * sin_theta)) - (pv * cos_theta)) + ((sin_phi * sin_theta) * UAV_GRAVITY);
    m.y.r = EKF_R_ACCEL_Y;

    m.z.h = (-(qv * cos_theta)) - g_cp_ct;
    m.z.c_phi = g_sp_ct;
    m.z.c_theta = (qv + (cos_phi * UAV_GRAVITY)) * sin_theta;
    m.z.r = EKF_R_ACCEL_Z;

    return m;
}

/* Apply one gated scalar correction: K = P C^T / S, x += K res, P -= K C P. */
static void correct(ekf_belief_t *b, const ekf_innovation_t *inno, bool *accept)
{
    const float k1_full = uav_safe_div(inno->m1, inno->s);
    const float k2_full = uav_safe_div(inno->m2, inno->s);
    const float gate_margin = EKF_GATE - uav_safe_div(inno->res * inno->res, inno->s);
    float k1 = 0.0f;
    float k2 = 0.0f;

    if (uav_latch_select(accept, gate_margin, 0.0f))
    {
        k1 = k1_full;
        k2 = k2_full;
    }

    b->phi = b->phi + (k1 * inno->res);
    b->theta = b->theta + (k2 * inno->res);
    b->p11 = b->p11 - (k1 * inno->m1);
    b->p12 = b->p12 - (k1 * inno->m2);
    b->p22 = b->p22 - (k2 * inno->m2);
}

/* Scalar update of an axis whose model depends on pitch only (a_x). */
static void update_pitch_axis(ekf_belief_t *b, const ekf_belief_t *lin, const ekf_axis_model_t *m, float meas,
                              bool *accept)
{
    ekf_innovation_t inno;
    const float pred = m->h + (m->c_theta * (b->theta - lin->theta));

    inno.res = meas - pred;
    inno.m1 = b->p12 * m->c_theta;
    inno.m2 = b->p22 * m->c_theta;
    inno.s = (inno.m2 * m->c_theta) + m->r;

    correct(b, &inno, accept);
}

/* Scalar update of an axis that depends on roll and pitch (a_y, a_z). */
static void update_axis(ekf_belief_t *b, const ekf_belief_t *lin, const ekf_axis_model_t *m, float meas, bool *accept)
{
    ekf_innovation_t inno;
    const float pred = (m->h + (m->c_phi * (b->phi - lin->phi))) + (m->c_theta * (b->theta - lin->theta));

    inno.res = meas - pred;
    inno.m1 = (b->p11 * m->c_phi) + (b->p12 * m->c_theta);
    inno.m2 = (b->p12 * m->c_phi) + (b->p22 * m->c_theta);
    inno.s = ((inno.m1 * m->c_phi) + (inno.m2 * m->c_theta)) + m->r;

    correct(b, &inno, accept);
}

void uav_ekf_step(uav_attitude_ekf_t *ekf, const uav_ekf_input_t *in, bool first)
{
    static const uav_limits_t pitch_limits = {-EKF_THETA_LIMIT, EKF_THETA_LIMIT};
    ekf_belief_t b = start_belief(ekf, in, first);
    ekf_belief_t lin;
    ekf_accel_model_t m;

    propagate(&b, in);

    /* all three axes are linearised at the propagated state */
    lin = b;
    m = accel_model(&lin, in);

    update_pitch_axis(&b, &lin, &m.x, in->ax, &ekf->accept_x);
    update_axis(&b, &lin, &m.y, in->ay, &ekf->accept_y);
    update_axis(&b, &lin, &m.z, in->az, &ekf->accept_z);

    ekf->phi = uav_wrap_angle(b.phi);
    ekf->theta = uav_clamp(b.theta, pitch_limits);
    ekf->p11 = b.p11;
    ekf->p12 = b.p12;
    ekf->p22 = b.p22;
}
