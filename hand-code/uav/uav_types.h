/*
 * Signal bundles passed between the autopilot modules.
 */
#ifndef UAV_TYPES_H
#define UAV_TYPES_H

/* Aircraft state as used by guidance and the autopilot (estimate or truth). */
typedef struct
{
    float pn;    /* north position [m]      */
    float pe;    /* east position [m]       */
    float h;     /* altitude [m]            */
    float va;    /* airspeed [m/s]          */
    float phi;   /* roll [rad]              */
    float theta; /* pitch [rad]             */
    float chi;   /* course [rad]            */
    float p;     /* roll rate [rad/s]       */
    float q;     /* pitch rate [rad/s]      */
    float r;     /* yaw rate [rad/s]        */
    float vg;    /* ground speed [m/s]      */
} uav_nav_t;

/* Outer-loop references produced by guidance. */
typedef struct
{
    float course_err; /* wrapped course error chi_c - chi [rad] */
    float course_cmd; /* wrapped course command chi_c [rad]     */
    float altitude;   /* altitude command h_c [m]                */
    float roll_ff;    /* roll feedforward phi_ff [rad]           */
} uav_refs_t;

/* Autopilot outputs. */
typedef struct
{
    float elevator;  /* delta_e [rad] */
    float aileron;   /* delta_a [rad] */
    float rudder;    /* delta_r [rad] */
    float throttle;  /* delta_t [-]   */
    float roll_cmd;  /* phi_c [rad]   */
    float pitch_cmd; /* theta_c [rad] */
} uav_actuators_t;

#endif /* UAV_TYPES_H */
