/*
 * Block-level equivalence: each hand-code helper in hand-code/uav/uav_math.c
 * against the X2C library block it replaces, for all inputs (and all block
 * parameters, where the block has any).
 *
 *   uav_wrap_angle(a + b)   == uAdd_Float32      uav_wrap_angle(a - b) == uSub_Float32
 *   uav_safe_div(a, b)      == Div_Float32       uav_abs(a)            == Abs_Float32
 *   uav_sqrt_abs(a)         == Sqrt_Float32      uav_atan(a)           == Atan2_Float32(a, 1)
 *   uav_clamp(a, {lo, hi})  == Saturation_Float32 (any lo, hi)
 *   a >= k ? a : k          == Maximum_Float32  (the GPS ground-speed floor)
 *   uav_latch_select(...)   == AutoSwitch_Float32 with Thresh_up == Thresh_down
 *                              (any non-NaN threshold, any previous selection)
 *
 * Results agree bit for bit, or are both NaN.
 */
#include <assert.h>
#include <math.h>
#include <stdbool.h>

#include "Abs_Float32.h"
#include "Atan2_Float32.h"
#include "AutoSwitch_Float32.h"
#include "Div_Float32.h"
#include "Maximum_Float32.h"
#include "Saturation_Float32.h"
#include "Sqrt_Float32.h"
#include "uAdd_Float32.h"
#include "uSub_Float32.h"
#include "uav_math.h"
#include "uav_fp_compare.h"

void harness(void)
{
    float a = nondet_float();
    float b = nondet_float();
    float one = 1.0f;

    UADD_FLOAT32 add = {0};
    add.In1 = &a;
    add.In2 = &b;
    uAdd_Float32_Update(&add);
    assert(uav_fp_same(add.Out, uav_wrap_angle(a + b)));

    USUB_FLOAT32 sub = {0};
    sub.Plus = &a;
    sub.Minus = &b;
    uSub_Float32_Update(&sub);
    assert(uav_fp_same(sub.Out, uav_wrap_angle(a - b)));

    DIV_FLOAT32 div = {0};
    div.Num = &a;
    div.Den = &b;
    Div_Float32_Update(&div);
    assert(uav_fp_same(div.Out, uav_safe_div(a, b)));

    ABS_FLOAT32 abs_blk = {0};
    abs_blk.In = &a;
    Abs_Float32_Update(&abs_blk);
    assert(uav_fp_same(abs_blk.Out, uav_abs(a)));

    SQRT_FLOAT32 sqrt_blk = {0};
    sqrt_blk.In = &a;
    Sqrt_Float32_Update(&sqrt_blk);
    assert(uav_fp_same(sqrt_blk.Out, uav_sqrt_abs(a)));

    ATAN2_FLOAT32 atan_blk = {0};
    atan_blk.y = &a;
    atan_blk.x = &one;
    Atan2_Float32_Update(&atan_blk);
    assert(uav_fp_same(atan_blk.Out, uav_atan(a)));

    SATURATION_FLOAT32 sat = {0};
    const uav_limits_t lim = {nondet_float(), nondet_float()};
    sat.In = &a;
    sat.max = lim.hi;
    sat.min = lim.lo;
    Saturation_Float32_Update(&sat);
    assert(uav_fp_same(sat.Out, uav_clamp(a, lim)));

    MAXIMUM_FLOAT32 max_blk = {0};
    max_blk.In1 = &a;
    max_blk.In2 = &b;
    Maximum_Float32_Update(&max_blk);
    assert(uav_fp_same(max_blk.Out, (a >= b) ? a : b));

    /* AutoSwitch as a latch: In1 = 1, In3 = 0, any previous selection */
    float on = 1.0f;
    float off = 0.0f;
    const float threshold = nondet_float();
    bool latched = nondet_bool();
    AUTOSWITCH_FLOAT32 sw = {0};
    __CPROVER_assume(!isnan(threshold));
    sw.In1 = &on;
    sw.Switch = &a;
    sw.In3 = &off;
    sw.Thresh_up = threshold;
    sw.Thresh_down = threshold;
    sw.Status = latched ? &on : &off;
    AutoSwitch_Float32_Update(&sw);
    assert(uav_latch_select(&latched, a, threshold) == (sw.Out == 1.0f));
    assert(latched == (sw.Status == &on));
}
