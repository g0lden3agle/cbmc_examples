/*
 * Justifies the AutoSwitch proof model (test/cbmc/stubs/x2c_autoswitch_model.c)
 * used by the uav_1x_step_* and uav_20 induction-step proofs: for any inputs,
 * any thresholds and any hysteresis state with Status pointing at In1 or In3
 * (distinct inputs, as in every switch of the generated model), the model and
 * X2C's library update give the same Out (bit for bit) and the same Status,
 * and Status still points at In1 or In3 afterwards.
 *
 * X2C_Init sets every Status to In3, so by induction over the update calls the
 * precondition holds in every reachable state of the generated model; the
 * step proofs' pre-states set every Status to In1 or In3 (x2c_uav_mbd_helper.c).
 */
#include <assert.h>
#include <stdbool.h>

#include "AutoSwitch_Float32.h"
#include "uav_fp_compare.h"

void AutoSwitch_Float32_Update_x2c(AUTOSWITCH_FLOAT32 *block);

void harness(void)
{
    float in1 = nondet_float();
    float sw = nondet_float();
    float in3 = nondet_float();
    const bool was_in1 = nondet_bool();
    AUTOSWITCH_FLOAT32 lib = {0};
    AUTOSWITCH_FLOAT32 model;

    lib.In1 = &in1;
    lib.Switch = &sw;
    lib.In3 = &in3;
    lib.Thresh_up = nondet_float();
    lib.Thresh_down = nondet_float();
    lib.Out = nondet_float();
    lib.Status = was_in1 ? &in1 : &in3;
    model = lib;
#ifdef UAV_NAN_TOLERANT
    model.Out = uav_any_fp_same(lib.Out);
#endif

    AutoSwitch_Float32_Update_x2c(&lib);
    AutoSwitch_Float32_Update(&model);

    assert(UAV_REG_SAME(model.Out, lib.Out));
    assert(model.Status == lib.Status);
    assert(lib.Status == lib.In1 || lib.Status == lib.In3);
}
