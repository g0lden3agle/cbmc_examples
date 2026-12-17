/*
 * Path following, Beard & McLain Ch 10: straight-line following (Alg. 5,
 * (10.8)) and orbit following (Alg. 6, (10.13)) with the orbit roll
 * feedforward (10.18); or, when no path is followed, direct course and
 * altitude commands.
 */
#ifndef UAV_GUIDANCE_H
#define UAV_GUIDANCE_H

#include <stdbool.h>

#include "uav_types.h"

/* What to follow this cycle. */
typedef struct
{
    bool follow_path;   /* true: follow the path below; false: track the direct commands */
    bool orbit;         /* path type: true = orbit, false = straight line                 */
    float course_cmd;   /* direct course command [rad], any value                         */
    float altitude_cmd; /* direct altitude command [m]                                    */
    float r_n;          /* line origin r [m]                                              */
    float r_e;
    float r_d;
    float q_n; /* line direction q (unit vector)                                 */
    float q_e;
    float q_d;
    float c_n; /* orbit centre c [m]                                             */
    float c_e;
    float c_d;
    float rho;    /* orbit radius [m]                                               */
    float lambda; /* orbit direction: +1 clockwise, -1 counter-clockwise            */
} uav_guidance_cmd_t;

/* Compute the course, altitude and roll-feedforward references for one cycle. */
void uav_guidance_step(const uav_nav_t *nav, const uav_guidance_cmd_t *cmd, uav_refs_t *ref);

#endif /* UAV_GUIDANCE_H */
