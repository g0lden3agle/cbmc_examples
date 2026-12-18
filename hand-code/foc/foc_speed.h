/*
 * Speed reference ramp, open-loop start-up angle and encoder speed estimate.
 */
#ifndef FOC_SPEED_H
#define FOC_SPEED_H

#include <stdbool.h>

#include "q31.h"

/* Start-up generator: slew-limited speed reference and the open-loop electrical angle integrated from it. */
typedef struct
{
    q31_t ramp;     /* rate-limited speed reference                          */
    uint64_t phase; /* open-loop angle accumulator, Q62, wraps at 2 pi       */
    bool running;   /* the generator was active in the previous sample       */
} foc_startup_t;

/* Command to the start-up generator for one sample. */
typedef struct
{
    q31_t speed_ref;   /* requested speed                               */
    q31_t speed_start; /* speed to start the ramp from (flying restart) */
    q31_t theta_start; /* angle to start the open-loop angle from       */
    bool active;       /* generate (true) or pass through (false)       */
} foc_startup_cmd_t;

typedef struct
{
    q31_t speed_ref; /* rate-limited speed reference */
    q31_t angle;     /* open-loop electrical angle   */
} foc_startup_out_t;

void foc_startup_init(foc_startup_t *s);

/*
 * While inactive the reference passes through unlimited and the angle is 0. On becoming active the ramp starts
 * at speed_start (the estimated speed, so a restart on a spinning rotor is a flying restart) and the angle at
 * theta_start (the encoder angle, so the hand-over to closed loop is seamless); then the ramp slews toward the
 * requested speed and the angle integrates the ramped reference.
 */
foc_startup_out_t foc_startup_step(foc_startup_t *s, const foc_startup_cmd_t *cmd);

/* Mechanical speed from encoder angle differences, low-pass filtered. */
typedef struct
{
    q31_t theta_prev; /* encoder angle of the previous sample                  */
    bool primed;      /* theta_prev is valid (not the first sample)            */
    q31_t raw_prev;   /* unfiltered speed of the previous sample               */
    q31_t speed;      /* filtered speed                                        */
} foc_speed_est_t;

void foc_speed_est_init(foc_speed_est_t *e);

/* Returns the filtered speed; the very first sample has no angle difference and counts as zero speed. */
q31_t foc_speed_est_step(foc_speed_est_t *e, q31_t theta_enc);

#endif /* FOC_SPEED_H */
