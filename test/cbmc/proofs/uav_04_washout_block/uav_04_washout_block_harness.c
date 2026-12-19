/*
 * Block-level equivalence: the hand-code yaw-damper washout (washout() in
 * hand-code/uav/uav_autopilot.c) against X2C's first-order transfer function
 * TF1_Float32 with the same coefficients, for any input and any filter state.
 */
#include <assert.h>

#include "TF1_Float32.h"
#include "uav_autopilot.c"
#include "uav_fp_compare.h"

void harness(void)
{
    float r = nondet_float();
    TF1_FLOAT32 blk = {0};
    uav_autopilot_t ap;

    blk.In = &r;
    blk.b0 = YAW_DAMPER_B0;
    blk.b1 = YAW_DAMPER_B1;
    blk.a0 = YAW_DAMPER_A0;
    blk.in_old = nondet_float();
    blk.Out = nondet_float();
    ap.yaw_r_old = UAV_REG_COUPLE(blk.in_old);
    ap.yaw_out_old = UAV_REG_COUPLE(blk.Out);

    const float y = washout(&ap, r);
    TF1_Float32_Update(&blk);

    assert(UAV_REG_SAME(y, blk.Out));
    assert(UAV_REG_SAME(ap.yaw_r_old, blk.in_old));
    assert(UAV_REG_SAME(ap.yaw_out_old, blk.Out));
}
