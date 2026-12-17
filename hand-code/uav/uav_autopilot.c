/*
 * Lateral and longitudinal autopilot loops (ISO C99).
 */
#include "uav_autopilot.h"

#include <stdbool.h>

#include "uav_math.h"
#include "uav_tuning.h"

/* Discrete PI with output limits and conditional-integration anti-windup. */
typedef struct
{
    float kp;             /* proportional gain                                    */
    float ki_ts;          /* integral gain times the sample time                  */
    uav_limits_t limits;  /* output limits                                        */
    float start;          /* integrator start value, or output start value        */
    bool start_at_output; /* true: first output = start (bumpless); false: I = start */
} pi_config_t;

void uav_autopilot_init(uav_autopilot_t *ap)
{
    ap->course_i = 0.0f;
    ap->altitude_i = 0.0f;
    ap->airspeed_i = 0.0f;
    ap->energy_i = 0.0f;
    ap->balance_i = 0.0f;
    ap->yaw_r_old = 0.0f;
    ap->yaw_out_old = 0.0f;
}

/*
 * y = kp e + I, limited; I += ki Ts e unless the output is saturated and e
 * would drive it further into saturation.
 */
static float pi_step(float *integ, const pi_config_t *c, float err, bool first)
{
    const float y_p = c->kp * err;
    float y;
    bool hold;

    if (first && c->start_at_output)
    {
        y = uav_clamp(c->start, c->limits);
        *integ = y - y_p;
    }
    else
    {
        if (first)
        {
            *integ = c->start;
        }
        y = y_p + *integ;
    }

    if (y > c->limits.hi)
    {
        y = c->limits.hi;
        hold = (err > 0.0f);
    }
    else if (y < c->limits.lo)
    {
        y = c->limits.lo;
        hold = (err < 0.0f);
    }
    else
    {
        hold = false;
    }

    if (!hold)
    {
        *integ = *integ + (c->ki_ts * err);
    }

    return y;
}

/* Yaw-damper washout kr s / (s + p_wo), Tustin: y = b0 r_old + b1 r - a0 y_old. */
static float washout(uav_autopilot_t *ap, float r)
{
    float y = YAW_DAMPER_B0 * ap->yaw_r_old;

    y = y + (YAW_DAMPER_B1 * r);
    y = y - (YAW_DAMPER_A0 * ap->yaw_out_old);

    ap->yaw_r_old = r;
    ap->yaw_out_old = y;

    return y;
}

static void lateral(uav_autopilot_t *ap, const uav_nav_t *nav, const uav_refs_t *ref, bool first, uav_actuators_t *act)
{
    static const pi_config_t course_pi = {COURSE_KP, COURSE_KI_TS, {-ROLL_LIMIT, ROLL_LIMIT}, 0.0f, false};
    static const uav_limits_t roll_limits = {-ROLL_LIMIT, ROLL_LIMIT};
    static const uav_limits_t rudder_limits = {-RUDDER_LIMIT, RUDDER_LIMIT};

    const float roll_pi = pi_step(&ap->course_i, &course_pi, ref->course_err, first);
    const float roll_cmd = uav_clamp(roll_pi + ref->roll_ff, roll_limits);

    act->roll_cmd = roll_cmd;
    act->aileron = uav_clamp(((roll_cmd - nav->phi) * ROLL_KP) - (nav->p * ROLL_KD), roll_limits);
    act->rudder = uav_clamp(washout(ap, nav->r), rudder_limits);
}

static void longitudinal(uav_autopilot_t *ap, const uav_nav_t *nav, const uav_refs_t *ref, const uav_lon_cmd_t *lon,
                         bool first, uav_actuators_t *act)
{
    static const pi_config_t altitude_pi = {ALT_KP, ALT_KI_TS, {-PITCH_CMD_LIMIT, PITCH_CMD_LIMIT}, 0.0f, false};
    static const pi_config_t airspeed_pi = {AIRSPEED_KP, AIRSPEED_KI_TS, {0.0f, 1.0f}, THROTTLE_TRIM, true};
    static const pi_config_t energy_pi = {TECS_E_KP, TECS_E_KI_TS, {0.0f, 1.0f}, THROTTLE_TRIM, true};
    static const pi_config_t balance_pi = {TECS_B_KP, TECS_B_KI_TS, {-PITCH_CMD_LIMIT, PITCH_CMD_LIMIT}, 0.0f, false};
    static const uav_limits_t h_err_limits = {-TECS_H_ERR_LIMIT, TECS_H_ERR_LIMIT};
    static const uav_limits_t elevator_limits = {-ELEVATOR_LIMIT, ELEVATOR_LIMIT};

    const float h_err = ref->altitude - nav->h;

    /* successive loop closure */
    const float pitch_slc = pi_step(&ap->altitude_i, &altitude_pi, h_err, first);
    const float throttle_slc = pi_step(&ap->airspeed_i, &airspeed_pi, lon->airspeed_cmd - nav->va, first);

    /* TECS: kinetic m/2 (Va_c^2 - Va^2) and potential m g sat(h_c - h) energy errors */
    const float kinetic_err = ((lon->airspeed_cmd * lon->airspeed_cmd) - (nav->va * nav->va)) * TECS_HALF_MASS;
    const float potential_err = uav_clamp(h_err, h_err_limits) * TECS_MASS_G;
    const float throttle_tecs = pi_step(&ap->energy_i, &energy_pi, potential_err + kinetic_err, first);
    const float pitch_tecs = pi_step(&ap->balance_i, &balance_pi, potential_err - kinetic_err, first);

    const float pitch_cmd = lon->use_tecs ? pitch_tecs : pitch_slc;

    act->pitch_cmd = pitch_cmd;
    act->throttle = lon->use_tecs ? throttle_tecs : throttle_slc;
    act->elevator = uav_clamp(((pitch_cmd - nav->theta) * PITCH_KP) - (nav->q * PITCH_KD), elevator_limits);
}

void uav_autopilot_step(uav_autopilot_t *ap, const uav_nav_t *nav, const uav_refs_t *ref, const uav_lon_cmd_t *lon,
                        bool first, uav_actuators_t *act)
{
    lateral(ap, nav, ref, first, act);
    longitudinal(ap, nav, ref, lon, first, act);
}
