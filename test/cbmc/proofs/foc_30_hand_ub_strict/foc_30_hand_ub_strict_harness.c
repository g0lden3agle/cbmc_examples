/*
 * Hand code alone, strict checks: from ANY controller state and with ANY
 * in-contract input sample (doc/foc/controller_interface.md, sec. 6: finite
 * floats with |x * scale| < 2^63), foc_ctrl_step() is free of undefined
 * behaviour (memory safety, integer overflow, conversion and shift checks all
 * on, plus CBMC's float overflow and NaN checks) and every output is written.
 */
#include <assert.h>

#include "foc_ctrl.c"

#include "foc_contract.h"

int64_t nondet_int64(void);
_Bool nondet_bool(void);

void harness(void)
{
    const foc_ctrl_in_t in = nondet_foc_ctrl_in();
    foc_ctrl_out_t out;

    foc_ctrl_init();
    s_ctrl.startup.ramp = nondet_int32();
    s_ctrl.startup.phase = (uint64_t)nondet_int64();
    s_ctrl.startup.running = nondet_bool();
    s_ctrl.speed.theta_prev = nondet_int32();
    s_ctrl.speed.primed = nondet_bool();
    s_ctrl.speed.raw_prev = nondet_int32();
    s_ctrl.speed.speed = nondet_int32();
    s_ctrl.speed_pi.integral = nondet_int64();
    s_ctrl.d_pi.integral = nondet_int64();
    s_ctrl.q_pi.integral = nondet_int64();
    s_ctrl.protection.latched = nondet_bool();

    foc_ctrl_step(&in, &out);

    assert(out.fault <= 1U);
    assert(foc_ctrl_n_inputs() == FOC_CTRL_N_INPUTS);
    assert(foc_ctrl_n_outputs() == FOC_CTRL_N_OUTPUTS);
}
