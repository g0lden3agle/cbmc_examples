/*
 * Hand code alone, strict checks: from ANY controller state and with ANY input
 * sample, uav_ctrl_step() is free of undefined behaviour (memory safety,
 * integer overflow, conversion and shift checks all on) and every output is
 * written. libm is the equivalence proofs' model (test/cbmc/stubs/
 * libm_uf_stub.c): an uninterpreted function of the argument, which can return
 * any value, so every result a real libm can give is covered. CBMC's own math
 * library is not used: its coverage differs between versions (6.6 has no body
 * for atan2f or asinf), and the dyadic fork replaces the calls under
 * --refine-dyadic, so the verdict would depend on which cbmc runs the proof.
 *
 * Float overflow and NaN are not flagged: +-Inf and NaN are data that the
 * controller must pass through (doc/uav/controller_interface.md, sec. 6).
 */
#include <assert.h>

#include "uav_ctrl.c"

#include "uav_fp_compare.h"

uav_ctrl_in_t nondet_uav_ctrl_in(void);
uav_ctrl_t nondet_uav_ctrl(void);

void harness(void)
{
    const uav_ctrl_in_t in = nondet_uav_ctrl_in();
    uav_ctrl_out_t out;

    uav_ctrl_init();
    s_ctrl = nondet_uav_ctrl();

    uav_ctrl_step(&in, &out);

    assert(s_ctrl.started);
    assert(uav_ctrl_n_inputs() == UAV_CTRL_N_INPUTS);
    assert(uav_ctrl_n_outputs() == UAV_CTRL_N_OUTPUTS);
}
