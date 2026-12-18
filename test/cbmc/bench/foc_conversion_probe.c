/*
 * Evidence for the check selection of foc_30_hand_ub_strict: every q31.c helper called with free inputs under
 * all of CBMC's UB checks including --conversion-check and --unsigned-overflow-check.
 *
 *   goto-cc -I../../../hand-code/foc foc_conversion_probe.c ../../../hand-code/foc/q31.c -o /tmp/probe.goto
 *   cbmc /tmp/probe.goto --function harness --unwind 1 --unwinding-assertions --bounds-check --pointer-check \
 *        --div-by-zero-check --signed-overflow-check --undefined-shift-check --conversion-check \
 *        --unsigned-overflow-check --object-bits 8
 *
 * Result (cbmc 6.11.0): 14 of 84 properties fail, all in the modular-arithmetic helpers (q31_sin/cos,
 * q31_angle_sub/from_phase, q31_phase_from_angle/add, q31_acc_add) and in this file's own nondet cast; every
 * failure is "signed to unsigned", "unsigned to unsigned" or "unsigned +/-" conversion or arithmetic, i.e.
 * defined C. All 70 other properties, including every conversion to a signed type, pass.
 */
#include "q31.h"

int32_t nondet_int32(void);
int64_t nondet_int64(void);
uint32_t nondet_uint32(void);

void harness(void)
{
    int32_t a = nondet_int32();
    int32_t b = nondet_int32();
    uint32_t s = nondet_uint32();
    volatile int32_t r;
    uint64_t p = (uint64_t)nondet_int64();
    int64_t acc = nondet_int64();

    __CPROVER_assume(s <= 31);
    r = q31_sin(a);
    r = q31_cos(a);
    r = q31_angle_sub(a, b);
    r = q31_add(a, b);
    r = q31_sub(a, b);
    r = q31_neg(a);
    r = q31_mul(a, b);
    r = q31_scale(a, b, s);
    r = q31_neg_half(a);
    r = q31_div(a, b);
    r = q31_hypot(a, b);
    r = q31_angle_from_phase(p);
    p = q31_phase_from_angle(a);
    q31_phase_add(&p, nondet_int64());
    q31_acc_add(&acc, nondet_int64());
    (void)r;
}
