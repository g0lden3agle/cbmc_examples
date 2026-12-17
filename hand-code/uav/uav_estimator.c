/*
 * State estimator: sensor low-pass filters, attitude EKF, GPS smoother (ISO C99).
 */
#include "uav_estimator.h"

#include <stdbool.h>

#include "uav_math.h"
#include "uav_tuning.h"

/* Coefficients of y_k = keep * y_{k-1} + gain * u_k. */
typedef struct
{
    float keep;
    float gain;
} lpf_coeffs_t;

void uav_estimator_init(uav_estimator_t *est)
{
    est->p = 0.0f;
    est->q = 0.0f;
    est->r = 0.0f;
    est->static_pres = 0.0f;
    est->diff_pres = 0.0f;
    est->vg = 0.0f;
    uav_ekf_init(&est->ekf);
    uav_gps_init(&est->gps);
}

/* Alpha filter (8.3); the first sample after init initialises the output. */
static float low_pass(float *y, float sample, const lpf_coeffs_t *c, bool first)
{
    if (first)
    {
        *y = sample;
    }
    else
    {
        *y = (*y * c->keep) + (sample * c->gain);
    }

    return *y;
}

void uav_estimator_step(uav_estimator_t *est, const uav_sensors_t *sensors, bool first, uav_nav_t *nav)
{
    static const lpf_coeffs_t gyro_lpf = {LPF_GYRO_KEEP, LPF_GYRO_GAIN};
    static const lpf_coeffs_t pres_lpf = {LPF_PRES_KEEP, LPF_PRES_GAIN};
    static const lpf_coeffs_t vg_lpf = {LPF_VG_KEEP, LPF_VG_GAIN};
    uav_ekf_input_t ekf_in;
    uav_gps_input_t gps_in;

    nav->p = low_pass(&est->p, sensors->gyro_x, &gyro_lpf, first);
    nav->q = low_pass(&est->q, sensors->gyro_y, &gyro_lpf, first);
    nav->r = low_pass(&est->r, sensors->gyro_z, &gyro_lpf, first);
    nav->h = low_pass(&est->static_pres, sensors->static_pres, &pres_lpf, first) * PRES_TO_ALTITUDE;
    nav->va = uav_sqrt_abs(low_pass(&est->diff_pres, sensors->diff_pres, &pres_lpf, first) * PRES_TO_VA_SQUARED);
    nav->vg = low_pass(&est->vg, sensors->gps_vg, &vg_lpf, first);

    ekf_in.p = nav->p;
    ekf_in.q = nav->q;
    ekf_in.r = nav->r;
    ekf_in.va = nav->va;
    ekf_in.ax = sensors->accel_x;
    ekf_in.ay = sensors->accel_y;
    ekf_in.az = sensors->accel_z;
    uav_ekf_step(&est->ekf, &ekf_in, first);
    nav->phi = est->ekf.phi;
    nav->theta = est->ekf.theta;

    gps_in.gps_n = sensors->gps_n;
    gps_in.gps_e = sensors->gps_e;
    gps_in.gps_course = sensors->gps_course;
    gps_in.vg = nav->vg;
    gps_in.phi = nav->phi;
    uav_gps_step(&est->gps, &gps_in, first);
    nav->pn = est->gps.pn;
    nav->pe = est->gps.pe;
    nav->chi = est->gps.chi;
}
