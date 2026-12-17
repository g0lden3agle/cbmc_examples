/*
 * Tuning constants for the UAV autopilot (Beard & McLain, "Small Unmanned
 * Aircraft", Ch 6 autopilot, Ch 8 estimator, Ch 10 path following).
 *
 * Values are single-precision literals. Gains come from the Ch 6 design rules
 * applied to the Ch 5 transfer functions at trim (Va = 25 m/s, h = 100 m) and
 * are quoted to 6 significant digits; the controller's behaviour is defined by
 * these literals, not by the unrounded design values.
 */
#ifndef UAV_TUNING_H
#define UAV_TUNING_H

/* ---------------------------------------------------------------- physics */
#define UAV_GRAVITY (9.81f)            /* g [m/s^2]                              */
#define UAV_INV_GRAVITY (0.101937f)    /* 1/g [s^2/m]                            */
#define UAV_PI (3.14159265358979f)     /* pi, rounded to float                   */
#define UAV_TWO_PI (6.28318530717959f) /* 2 pi, rounded to float (= 2 * UAV_PI) */
#define UAV_HALF_PI (1.5708f)          /* pi/2 as used by the orbit law          */

/* -------------------------------------------------- sensor low-pass (8.3) */
/* y_k = KEEP * y_{k-1} + GAIN * u_k, with KEEP = exp(-2 pi f_c Ts). */
#define LPF_GYRO_KEEP (0.28461f) /* f_c = 20 Hz */
#define LPF_GYRO_GAIN (0.71539f)
#define LPF_PRES_KEEP (0.881911f) /* f_c = 2 Hz  */
#define LPF_PRES_GAIN (0.118089f)
#define LPF_VG_KEEP (0.9f) /* GPS ground speed, alpha = 0.9 (8.14) */
#define LPF_VG_GAIN (0.1f)

#define PRES_TO_ALTITUDE (0.0803791f) /* 1/(rho g) [m/Pa]: h = p_static / (rho g)    (8.7) */
#define PRES_TO_VA_SQUARED (1.57704f) /* 2/rho [m^3/kg]: Va^2 = 2 p_diff / rho      (8.8) */

/* ------------------------------------------------ attitude EKF (8.9.1) */
#define EKF_P0 (0.0304617f)           /* initial variance (10 deg)^2 [rad^2]       */
#define EKF_GYRO_VAR (0.00000514803f) /* gyro noise (0.13 deg/s)^2                  */
#define EKF_Q (0.000001f)             /* attitude process noise [rad^2/s]           */
#define EKF_Q_THETA (0.00000614803f)  /* EKF_GYRO_VAR + EKF_Q, pitch diagonal       */
#define EKF_R_ACCEL_X (0.5f)          /* accelerometer variance [(m/s^2)^2]         */
#define EKF_R_ACCEL_Y (8.0f)          /* y de-weighted: roll acceleration leaks in  */
#define EKF_R_ACCEL_Z (0.5f)
#define EKF_GATE (3.84f)          /* chi^2(1) 95 % gate on res^2 / S            */
#define EKF_THETA_LIMIT (1.5608f) /* |theta| <= pi/2 - 0.01                     */

/* -------------------------------------------------- GPS smoother (8.10) */
#define GPS_VG_MIN (5.0f)           /* ground speed floor for chi_dot = g tan(phi) / Vg [m/s] */
#define GPS_NEW_FIX_EPS (0.000001f) /* |change| that marks a new GPS sample          */
#define GPS_CORRECTION (0.5f)       /* fixed correction gain toward a new fix            */

/* ------------------------------------------------ path following (Ch 10) */
#define PATH_K_LINE (0.02f)           /* k_path [1/m]                          (10.8) */
#define PATH_CHI_INF_GAIN (0.666667f) /* chi_inf * 2/pi, chi_inf = 60 deg      (10.8) */
#define PATH_K_ORBIT (2.0f)           /* k_orbit [-]                          (10.13) */

/* ------------------------------------------------------- lateral (6.1.1) */
#define COURSE_KP (3.0581f)        /* course PI: kp                         */
#define COURSE_KI_TS (0.00917431f) /* course PI: ki * Ts                    */
#define ROLL_LIMIT (0.785398f)     /* |phi_c| and |delta_a| limit, 45 deg   */
#define ROLL_KP (1.5f)             /* roll PD: kp                           */
#define ROLL_KD (0.0165722f)       /* roll PD: kd (on p)                    */
#define YAW_DAMPER_B1 (0.196367f)  /* washout kr s/(s + p_wo), Tustin       */
#define YAW_DAMPER_B0 (-0.196367f)
#define YAW_DAMPER_A0 (-0.995498f)
#define RUDDER_LIMIT (0.785398f)

/* -------------------------------------------------- longitudinal (6.1.2) */
#define ALT_KP (0.0465131f) /* altitude-from-pitch PI               */
#define ALT_KI_TS (0.000103363f)
#define PITCH_CMD_LIMIT (0.523599f) /* |theta_c| limit, 30 deg              */
#define AIRSPEED_KP (0.158606f)     /* airspeed-from-throttle PI            */
#define AIRSPEED_KI_TS (0.00105469f)
#define THROTTLE_TRIM (0.773518f) /* trim throttle: PI start value         */
#define PITCH_KP (-4.5f)          /* pitch PD: kp                          */
#define PITCH_KD (-0.481437f)     /* pitch PD: kd (on q)                   */
#define ELEVATOR_LIMIT (0.785398f)

/* ---------------------------------------------------------- TECS (6.2) */
#define TECS_HALF_MASS (5.5f)    /* m/2 [kg]: kinetic energy error gain   */
#define TECS_MASS_G (107.91f)    /* m g [N]: potential energy error gain  */
#define TECS_H_ERR_LIMIT (15.0f) /* altitude error used by TECS [m]       */
#define TECS_E_KP (0.0001f)      /* total-energy PI -> throttle           */
#define TECS_E_KI_TS (0.0000002f)
#define TECS_B_KP (0.0003f) /* energy-balance PI -> pitch            */
#define TECS_B_KI_TS (0.0000004f)

/* ----------------------------------------------------------- mode flags */
#define UAV_MODE_THRESHOLD (0.5f) /* mode and path-type inputs: >= 0.5 is "set" */

#endif /* UAV_TUNING_H */
