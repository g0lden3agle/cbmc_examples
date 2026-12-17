/*
 * UAV controller: estimator -> guidance -> autopilot, one call per 10 ms
 * sample (ISO C99 / MISRA C:2012 / BARR-C:2018).
 *
 * Implements the interface in model/uav/uav_ctrl_io.h (see
 * doc/uav/controller_interface.md). The controller is single-instance: all
 * state lives in s_ctrl.
 */
#include "uav_ctrl_io.h"

#include <stdbool.h>

#include "uav_autopilot.h"
#include "uav_estimator.h"
#include "uav_guidance.h"
#include "uav_math.h"
#include "uav_tuning.h"
#include "uav_types.h"

typedef struct
{
    bool started;   /* false until the first uav_ctrl_step() after init */
    bool use_truth; /* latched mode flags (a NaN command keeps the last setting) */
    bool follow_path;
    bool orbit;
    bool use_tecs;
    uav_estimator_t est;
    uav_autopilot_t ap;
} uav_ctrl_t;

static uav_ctrl_t s_ctrl;

/* Latch the four mode inputs; each keeps its previous value when its input is NaN. */
static void update_modes(const uav_ctrl_in_t *in)
{
    (void)uav_latch_select(&s_ctrl.use_truth, in->mode_est, UAV_MODE_THRESHOLD);
    (void)uav_latch_select(&s_ctrl.follow_path, in->mode_guide, UAV_MODE_THRESHOLD);
    (void)uav_latch_select(&s_ctrl.use_tecs, in->mode_lon, UAV_MODE_THRESHOLD);
    (void)uav_latch_select(&s_ctrl.orbit, in->path_type, UAV_MODE_THRESHOLD);
}

static void read_sensors(const uav_ctrl_in_t *in, uav_sensors_t *sensors)
{
    sensors->gyro_x = in->gyro_x;
    sensors->gyro_y = in->gyro_y;
    sensors->gyro_z = in->gyro_z;
    sensors->accel_x = in->accel_x;
    sensors->accel_y = in->accel_y;
    sensors->accel_z = in->accel_z;
    sensors->static_pres = in->static_pres;
    sensors->diff_pres = in->diff_pres;
    sensors->gps_n = in->gps_n;
    sensors->gps_e = in->gps_e;
    sensors->gps_vg = in->gps_Vg;
    sensors->gps_course = in->gps_course;
}

static void read_truth(const uav_ctrl_in_t *in, uav_nav_t *nav)
{
    nav->pn = in->true_pn;
    nav->pe = in->true_pe;
    nav->h = in->true_h;
    nav->va = in->true_Va;
    nav->phi = in->true_phi;
    nav->theta = in->true_theta;
    nav->chi = in->true_chi;
    nav->p = in->true_p;
    nav->q = in->true_q;
    nav->r = in->true_r;
    nav->vg = in->true_Vg;
}

static void read_guidance_cmd(const uav_ctrl_in_t *in, uav_guidance_cmd_t *cmd)
{
    cmd->follow_path = s_ctrl.follow_path;
    cmd->orbit = s_ctrl.orbit;
    cmd->course_cmd = in->cmd_chi;
    cmd->altitude_cmd = in->cmd_h;
    cmd->r_n = in->path_r_n;
    cmd->r_e = in->path_r_e;
    cmd->r_d = in->path_r_d;
    cmd->q_n = in->path_q_n;
    cmd->q_e = in->path_q_e;
    cmd->q_d = in->path_q_d;
    cmd->c_n = in->path_c_n;
    cmd->c_e = in->path_c_e;
    cmd->c_d = in->path_c_d;
    cmd->rho = in->path_rho;
    cmd->lambda = in->path_lambda;
}

static void write_outputs(const uav_nav_t *nav, const uav_refs_t *ref, const uav_actuators_t *act, uav_ctrl_out_t *out)
{
    out->delta_e = act->elevator;
    out->delta_a = act->aileron;
    out->delta_r = act->rudder;
    out->delta_t = act->throttle;
    out->est_pn = nav->pn;
    out->est_pe = nav->pe;
    out->est_h = nav->h;
    out->est_Va = nav->va;
    out->est_phi = nav->phi;
    out->est_theta = nav->theta;
    out->est_chi = nav->chi;
    out->est_p = nav->p;
    out->est_q = nav->q;
    out->est_r = nav->r;
    out->est_Vg = nav->vg;
    out->ref_h = ref->altitude;
    out->ref_chi = ref->course_cmd;
    out->ref_phi = act->roll_cmd;
    out->ref_theta = act->pitch_cmd;
}

void uav_ctrl_init(void)
{
    s_ctrl.started = false;
    s_ctrl.use_truth = false;
    s_ctrl.follow_path = false;
    s_ctrl.orbit = false;
    s_ctrl.use_tecs = false;
    uav_estimator_init(&s_ctrl.est);
    uav_autopilot_init(&s_ctrl.ap);
}

void uav_ctrl_step(const uav_ctrl_in_t *in, uav_ctrl_out_t *out)
{
    const bool first = !s_ctrl.started;
    uav_sensors_t sensors;
    uav_nav_t estimate;
    uav_nav_t nav;
    uav_guidance_cmd_t guidance_cmd;
    uav_refs_t ref;
    uav_lon_cmd_t lon;
    uav_actuators_t act;

    update_modes(in);

    /* the estimator runs in every mode so it stays continuous across mode changes */
    read_sensors(in, &sensors);
    uav_estimator_step(&s_ctrl.est, &sensors, first, &estimate);

    if (s_ctrl.use_truth)
    {
        read_truth(in, &nav);
    }
    else
    {
        nav = estimate;
    }

    read_guidance_cmd(in, &guidance_cmd);
    uav_guidance_step(&nav, &guidance_cmd, &ref);

    lon.airspeed_cmd = in->cmd_Va;
    lon.use_tecs = s_ctrl.use_tecs;
    uav_autopilot_step(&s_ctrl.ap, &nav, &ref, &lon, first, &act);

    write_outputs(&nav, &ref, &act, out);

    s_ctrl.started = true;
}

int uav_ctrl_n_inputs(void)
{
    return UAV_CTRL_N_INPUTS;
}

int uav_ctrl_n_outputs(void)
{
    return UAV_CTRL_N_OUTPUTS;
}
