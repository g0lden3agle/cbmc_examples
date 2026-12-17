/*
 * Two-state (roll, pitch) attitude EKF, Beard & McLain Sec. 8.9.1 (Alg. 4).
 *
 * Propagation: Euler step of the gyro-driven kinematics (8.21) with gyro noise
 * mapped through G and a small process noise. Correction: one scalar
 * accelerometer update per axis (x, y, z) in sequence, each linearised at the
 * propagated state and gated by a chi^2(1) test (res^2 / S <= 3.84).
 */
#ifndef UAV_ATTITUDE_EKF_H
#define UAV_ATTITUDE_EKF_H

#include <stdbool.h>

typedef struct
{
    float phi;   /* roll estimate, wrapped to [-pi, pi) [rad]        */
    float theta; /* pitch estimate, limited to EKF_THETA_LIMIT [rad] */
    float p11;   /* covariance P = [p11 p12; p12 p22]               */
    float p12;
    float p22;
    bool accept_x; /* last gate decision of each accelerometer axis;   */
    bool accept_y; /* kept when the gate test is undefined (NaN)       */
    bool accept_z;
} uav_attitude_ekf_t;

/* Measurements and estimates the EKF runs on. */
typedef struct
{
    float p; /* filtered body rates [rad/s] */
    float q;
    float r;
    float va; /* airspeed [m/s] */
    float ax; /* specific force [m/s^2] */
    float ay;
    float az;
} uav_ekf_input_t;

/* Power-on state. */
void uav_ekf_init(uav_attitude_ekf_t *ekf);

/*
 * One EKF cycle. On the first cycle after init (first == true) the state is
 * seeded from the accelerometer, phi = atan2(-ay, -az), theta = asin(ax / g),
 * with P = EKF_P0 * I. Results are left in ekf->phi and ekf->theta.
 */
void uav_ekf_step(uav_attitude_ekf_t *ekf, const uav_ekf_input_t *in, bool first);

#endif /* UAV_ATTITUDE_EKF_H */
