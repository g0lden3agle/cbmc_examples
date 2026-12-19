/*
 * Block-level equivalence: the hand-code PI (pi_step() in
 * hand-code/uav/uav_autopilot.c) against X2C's PILimit_Float32, for any
 * gains, any output limits, any init value, any integrator state, any input,
 * on the first call after enable and on every later call, with either X2C
 * init handling (0: integrator starts at Init; 1: output starts at Init).
 *
 * Precondition (init handling 1 only): |ki * Ts| > FLT_EPSILON. X2C then
 * treats the block as a PI; with a zero integral gain it would instead clear
 * the integrator, a case the hand code does not have (no hand-code PI has a
 * zero integral gain).
 */
#include <assert.h>
#include <float.h>
#include <math.h>

#include "PILimit_Float32.h"
#include "uav_autopilot.c"
#include "uav_fp_compare.h"

unsigned char nondet_uchar(void);

void harness(void)
{
    float in = nondet_float();
    float init = nondet_float();
    float max = nondet_float();
    float min = nondet_float();
    bool enable = true;
    PILIMIT_FLOAT32 blk = {0};

    blk.In = &in;
    blk.Init = &init;
    blk.max = &max;
    blk.min = &min;
    blk.Enable = &enable;
    blk.b0 = nondet_float(); /* ki * Ts */
    blk.b1 = nondet_float(); /* kp      */
    blk.i_old = nondet_float();
    blk.enable_old = nondet_bool();
    blk.initHandling = nondet_uchar();
    __CPROVER_assume(blk.initHandling <= 1u);
    __CPROVER_assume(blk.initHandling == 0u || fabsf(blk.b0) > FLT_EPSILON);

    const pi_config_t cfg = {blk.b1, blk.b0, {min, max}, init, blk.initHandling == 1u};
    float integ = UAV_REG_COUPLE(blk.i_old);
    const bool first = !blk.enable_old;

    const float y = pi_step(&integ, &cfg, in, first);
    PILimit_Float32_Update(&blk);

    assert(UAV_REG_SAME(y, blk.Out));
    assert(UAV_REG_SAME(integ, blk.i_old));
    assert(blk.enable_old);
}
