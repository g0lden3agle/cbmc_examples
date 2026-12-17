/*
 * State estimator, Beard & McLain Ch 8.
 *
 *   - first-order low-pass filters on the rate gyros, the pressure sensors and
 *     the GPS ground speed (8.3), initialised to the first sample;
 *   - altitude and airspeed from the filtered pressures (8.7, 8.8);
 *   - roll and pitch from the attitude EKF (uav_attitude_ekf.h);
 *   - position and course from the GPS smoother (uav_gps_smoother.h).
 */
#ifndef UAV_ESTIMATOR_H
#define UAV_ESTIMATOR_H

#include <stdbool.h>

#include "uav_attitude_ekf.h"
#include "uav_gps_smoother.h"
#include "uav_types.h"

typedef struct
{
    float p;           /* filtered gyro x [rad/s]             */
    float q;           /* filtered gyro y [rad/s]             */
    float r;           /* filtered gyro z [rad/s]             */
    float static_pres; /* filtered static pressure [Pa]       */
    float diff_pres;   /* filtered differential pressure [Pa] */
    float vg;          /* filtered GPS ground speed [m/s]     */
    uav_attitude_ekf_t ekf;
    uav_gps_smoother_t gps;
} uav_estimator_t;

/* Raw sensor sample, as delivered once per control period. */
typedef struct
{
    float gyro_x;
    float gyro_y;
    float gyro_z;
    float accel_x;
    float accel_y;
    float accel_z;
    float static_pres;
    float diff_pres;
    float gps_n;
    float gps_e;
    float gps_vg;
    float gps_course;
} uav_sensors_t;

/* Power-on state. */
void uav_estimator_init(uav_estimator_t *est);

/*
 * Run one estimator cycle on a sensor sample and write the full navigation
 * estimate to *nav. first == true on the first cycle after init.
 */
void uav_estimator_step(uav_estimator_t *est, const uav_sensors_t *sensors, bool first, uav_nav_t *nav);

#endif /* UAV_ESTIMATOR_H */
