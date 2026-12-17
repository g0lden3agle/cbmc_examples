/*
 * Fixed-gain GPS position/course smoother (ISO C99).
 */
#include "uav_gps_smoother.h"

#include <math.h>
#include <stdbool.h>

#include "uav_ctrl_io.h"
#include "uav_math.h"
#include "uav_tuning.h"

void uav_gps_init(uav_gps_smoother_t *gps)
{
    gps->pn = 0.0f;
    gps->pe = 0.0f;
    gps->chi = 0.0f;
    gps->last_n = 0.0f;
    gps->last_e = 0.0f;
    gps->last_course = 0.0f;
    gps->new_fix = false;
}

/* A new fix is any change of the held GPS sample since the previous cycle. */
static bool detect_new_fix(uav_gps_smoother_t *gps, const uav_gps_input_t *in)
{
    const float change = (uav_abs(in->gps_n - gps->last_n) + uav_abs(in->gps_e - gps->last_e)) +
                         uav_abs(in->gps_course - gps->last_course);

    gps->last_n = in->gps_n;
    gps->last_e = in->gps_e;
    gps->last_course = in->gps_course;

    return uav_latch_select(&gps->new_fix, change, GPS_NEW_FIX_EPS);
}

void uav_gps_step(uav_gps_smoother_t *gps, const uav_gps_input_t *in, bool first)
{
    const bool new_fix = detect_new_fix(gps, in);

    if (first)
    {
        gps->pn = in->gps_n;
        gps->pe = in->gps_e;
        gps->chi = uav_wrap_angle(in->gps_course);
    }
    else
    {
        /* propagate one step with the coordinated-turn model */
        const float vg_floor = (in->vg >= GPS_VG_MIN) ? in->vg : GPS_VG_MIN;
        const float tan_phi = uav_safe_div(sinf(in->phi), cosf(in->phi));
        const float chi_dot = uav_safe_div(tan_phi, vg_floor) * UAV_GRAVITY;
        const float chi_pred = uav_wrap_angle(gps->chi + (chi_dot * UAV_CTRL_TS));
        const float pn_pred = gps->pn + ((in->vg * cosf(gps->chi)) * UAV_CTRL_TS);
        const float pe_pred = gps->pe + ((in->vg * sinf(gps->chi)) * UAV_CTRL_TS);

        if (new_fix)
        {
            /* pull the prediction toward the fix */
            const float chi_err = uav_wrap_angle(in->gps_course - chi_pred);

            gps->chi = uav_wrap_angle(chi_pred + (chi_err * GPS_CORRECTION));
            gps->pn = pn_pred + ((in->gps_n - pn_pred) * GPS_CORRECTION);
            gps->pe = pe_pred + ((in->gps_e - pe_pred) * GPS_CORRECTION);
        }
        else
        {
            gps->chi = chi_pred;
            gps->pn = pn_pred;
            gps->pe = pe_pred;
        }
    }
}
