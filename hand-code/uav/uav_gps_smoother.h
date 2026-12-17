/*
 * Fixed-gain GPS smoother (the idea of Beard & McLain Sec. 8.10 without the
 * full EKF).
 *
 * Between 1 Hz GPS fixes the position and course are propagated with the
 * coordinated-turn model (5.15):
 *   chi_dot = g tan(phi) / Vg,  pn_dot = Vg cos(chi),  pe_dot = Vg sin(chi);
 * on each new fix (detected as a change in the held GPS sample) they are pulled
 * halfway toward the fix. Plain low-pass filtering of 1 Hz fixes lags by about
 * half a second, which is enough to make the course loop limit-cycle.
 */
#ifndef UAV_GPS_SMOOTHER_H
#define UAV_GPS_SMOOTHER_H

#include <stdbool.h>

typedef struct
{
    float pn;     /* north position estimate [m]                */
    float pe;     /* east position estimate [m]                 */
    float chi;    /* course estimate, wrapped [rad]             */
    float last_n; /* GPS sample seen on the previous cycle      */
    float last_e;
    float last_course;
    bool new_fix; /* last new-fix decision, kept if the test is NaN */
} uav_gps_smoother_t;

/* GPS sample plus the estimates the smoother propagates with. */
typedef struct
{
    float gps_n;      /* held GPS north [m]                  */
    float gps_e;      /* held GPS east [m]                   */
    float gps_course; /* held GPS course [rad]               */
    float vg;         /* filtered ground speed [m/s]         */
    float phi;        /* roll estimate [rad]                 */
} uav_gps_input_t;

/* Power-on state. */
void uav_gps_init(uav_gps_smoother_t *gps);

/*
 * One smoother cycle. On the first cycle after init (first == true) the state
 * is taken from the GPS sample. Results are left in gps->pn, gps->pe, gps->chi.
 */
void uav_gps_step(uav_gps_smoother_t *gps, const uav_gps_input_t *in, bool first);

#endif /* UAV_GPS_SMOOTHER_H */
