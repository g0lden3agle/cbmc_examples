/*
 * Block-level equivalence: the hand-code PI (foc_pi_step() in
 * hand-code/foc/foc_pi.c) against X2C's PILimit_FiP32, for any gains
 * (Kp mantissa and shift, Ki Ts mantissa), any output limits, any integrator
 * state, any error input, whether the block was enabled in the previous
 * sample or not (the enable edge), and with the block enabled or disabled.
 *
 * Preconditions, which hold for all three PI blocks of the generated model
 * (foc_01_init_harness.c asserts them on the generated parameters):
 *   Init == 0 and initHandling == 0 (the integrator starts at Init = 0 on the
 *   rising edge of Enable), sfrb0 == 31 (Ki Ts is a Q31 number, so the integral
 *   step is the plain product).
 *
 * Coupling (foc_state_map.h): enable_old ? i_old == integral : integral == 0.
 * The proof checks the same coupling after the step, and the outputs.
 */
#include <assert.h>
#include <stdbool.h>

#include "PILimit_FiP32.h"
#include "foc_pi.h"

int64_t nondet_int64(void);
int32_t nondet_int32(void);
uint32_t nondet_uint32(void);
_Bool nondet_bool(void);

void harness(void)
{
    PILIMIT_FIP32 blk = {0};
    int32_t in = nondet_int32();
    int32_t init = 0;
    int32_t max = nondet_int32();
    int32_t min = nondet_int32();
    bool enable = nondet_bool();
    const uint32_t kp_shift = nondet_uint32();

    __CPROVER_assume(kp_shift <= 62U);

    blk.In = &in;
    blk.Init = &init;
    blk.max = &max;
    blk.min = &min;
    blk.Enable = &enable;
    blk.b0 = nondet_int32(); /* Ki Ts */
    blk.b1 = nondet_int32(); /* Kp mantissa */
    blk.sfrb0 = 31u;
    blk.sfrb1 = (uint8)kp_shift;
    blk.initHandling = 0u;
    blk.i_old = nondet_int64();
    blk.enable_old = nondet_bool();

    foc_pi_t pi;
    const foc_pi_config_t cfg = {blk.b1, kp_shift, blk.b0};
    const q31_range_t limits = {min, max};

    pi.integral = blk.enable_old ? blk.i_old : 0;

    const q31_t out = foc_pi_step(&pi, &cfg, in, limits, enable);
    PILimit_FiP32_Update(&blk);

    assert(out == blk.Out);
    assert(blk.enable_old == enable);
    assert(blk.enable_old ? (blk.i_old == pi.integral) : (pi.integral == 0));
}
