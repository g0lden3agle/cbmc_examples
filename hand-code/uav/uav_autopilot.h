/*
 * Autopilot, Beard & McLain Ch 6.
 *
 * Lateral (6.1.1): course PI -> roll command (+ feedforward) -> roll PD with
 * rate feedback -> aileron; washout yaw damper on r -> rudder.
 * Longitudinal: successive loop closure (6.1.2), altitude PI -> pitch command
 * and airspeed PI -> throttle; or TECS (6.2), total-energy PI -> throttle and
 * energy-balance PI -> pitch command. Pitch PD with rate feedback -> elevator.
 *
 * All four longitudinal PIs run every cycle, so their integrators keep
 * tracking whichever law is not selected.
 */
#ifndef UAV_AUTOPILOT_H
#define UAV_AUTOPILOT_H

#include <stdbool.h>

#include "uav_types.h"

typedef struct
{
    float course_i;    /* course PI integrator [rad]              */
    float altitude_i;  /* altitude PI integrator [rad]            */
    float airspeed_i;  /* airspeed PI integrator [-]              */
    float energy_i;    /* TECS total-energy PI integrator [-]     */
    float balance_i;   /* TECS energy-balance PI integrator [rad] */
    float yaw_r_old;   /* washout: previous input r [rad/s]       */
    float yaw_out_old; /* washout: previous output [rad]          */
} uav_autopilot_t;

/* Longitudinal commands. */
typedef struct
{
    float airspeed_cmd; /* commanded airspeed [m/s]                         */
    bool use_tecs;      /* true: TECS; false: successive loop closure       */
} uav_lon_cmd_t;

/* Power-on state. */
void uav_autopilot_init(uav_autopilot_t *ap);

/*
 * One autopilot cycle. first == true on the first cycle after init: the
 * course, altitude and balance integrators start from zero, the throttle PIs
 * start with the trim throttle as their output.
 */
void uav_autopilot_step(uav_autopilot_t *ap, const uav_nav_t *nav, const uav_refs_t *ref, const uav_lon_cmd_t *lon,
                        bool first, uav_actuators_t *act);

#endif /* UAV_AUTOPILOT_H */
