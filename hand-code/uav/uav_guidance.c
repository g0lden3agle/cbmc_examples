/*
 * Straight-line and orbit path following (ISO C99).
 */
#include "uav_guidance.h"

#include <math.h>
#include <stdbool.h>

#include "uav_math.h"
#include "uav_tuning.h"

/* Line following (Alg. 5): course from the cross-track error, altitude (10.5). */
static void follow_line(const uav_nav_t *nav, const uav_guidance_cmd_t *cmd, uav_refs_t *ref)
{
    const float chi_q = atan2f(cmd->q_e, cmd->q_n);
    const float e_n = nav->pn - cmd->r_n;
    const float e_e = nav->pe - cmd->r_e;

    /* cross-track error e_py (10.1) and course command (10.8) */
    const float e_py = (cosf(chi_q) * e_e) - (sinf(chi_q) * e_n);
    const float course_err = uav_wrap_angle(chi_q - nav->chi) - (uav_atan(e_py * PATH_K_LINE) * PATH_CHI_INF_GAIN);

    /* altitude: project e_p onto the vertical plane containing q,
     * n = (q_e, -q_n) / |q_ne|, s = e_p - (e_p . n) n, h_c = -r_d - |s| q_d / |q_ne| */
    const float q_ne = uav_sqrt_abs((cmd->q_n * cmd->q_n) + (cmd->q_e * cmd->q_e));
    const float n_n = uav_safe_div(cmd->q_e, q_ne);
    const float n_e = uav_safe_div(-cmd->q_n, q_ne);
    const float dot = (e_n * n_n) + (e_e * n_e);
    const float s_n = e_n - (dot * n_n);
    const float s_e = e_e - (dot * n_e);
    const float s_len = uav_sqrt_abs((s_n * s_n) + (s_e * s_e));

    ref->course_err = uav_wrap_angle(course_err);
    ref->altitude = (-cmd->r_d) - (s_len * uav_safe_div(cmd->q_d, q_ne));
    ref->roll_ff = 0.0f;
}

/* Orbit following (Alg. 6): course (10.13), altitude, roll feedforward (10.18). */
static void follow_orbit(const uav_nav_t *nav, const uav_guidance_cmd_t *cmd, uav_refs_t *ref)
{
    const float d_n = nav->pn - cmd->c_n;
    const float d_e = nav->pe - cmd->c_e;
    const float dist = uav_sqrt_abs((d_n * d_n) + (d_e * d_e));
    const float varphi = atan2f(d_e, d_n);
    const float approach = uav_atan(uav_safe_div(dist - cmd->rho, cmd->rho) * PATH_K_ORBIT);
    const float course_err = uav_wrap_angle(varphi - nav->chi) + (cmd->lambda * (approach + UAV_HALF_PI));

    ref->course_err = uav_wrap_angle(course_err);
    ref->altitude = -cmd->c_d;
    /* chi - psi ~ 0: no heading estimate is available */
    ref->roll_ff = cmd->lambda * uav_atan(uav_safe_div(nav->vg * nav->vg, cmd->rho * UAV_GRAVITY));
}

void uav_guidance_step(const uav_nav_t *nav, const uav_guidance_cmd_t *cmd, uav_refs_t *ref)
{
    if (!cmd->follow_path)
    {
        ref->course_err = uav_wrap_angle(cmd->course_cmd - nav->chi);
        ref->altitude = cmd->altitude_cmd;
        ref->roll_ff = 0.0f;
    }
    else if (cmd->orbit)
    {
        follow_orbit(nav, cmd, ref);
    }
    else
    {
        follow_line(nav, cmd, ref);
    }

    ref->course_cmd = uav_wrap_angle(nav->chi + ref->course_err);
}
