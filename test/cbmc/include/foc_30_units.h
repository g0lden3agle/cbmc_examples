#ifndef FOC_30_UNITS_H
#define FOC_30_UNITS_H

/*
 * Shared units of the foc_30b..e proofs: absence of undefined behaviour of the hand code, function by function.
 *
 * foc_30_hand_ub_strict proves it for the whole foc_ctrl_step() at once (the benchmark: too big for MiniSat under
 * the cap). These proofs split it. Each module function is called with ARBITRARY arguments (any int32 value, any
 * state, any in-contract float) apart from the documented preconditions of q31.h (shift counts, finite floats), all
 * checks on (bounds, pointers, signed/unsigned overflow, conversions, shifts, division, float overflow, NaN). A
 * function that is UB-free for every argument is UB-free in every context, so the proofs compose: together with
 * foc_30e (the glue in foc_ctrl.c with every callee's body removed, i.e. returning arbitrary values and
 * leaving its out-arguments arbitrary) they cover everything foc_ctrl_step() executes, for a larger set of
 * contexts than foc_30_hand_ub_strict.
 *
 * The harness selects units with U_* macros.
 */
#include <assert.h>
#include <stdbool.h>

#include "foc_contract.h"
#include "foc_modulation.h"
#include "foc_pi.h"
#include "foc_protection.h"
#include "foc_speed.h"
#include "foc_transforms.h"
#include "q31.h"

int64_t nondet_int64(void);
uint32_t nondet_uint32(void);
_Bool nondet_bool(void);

static q31_range_t nondet_range(void)
{
    q31_range_t r;

    r.lo = nondet_int32();
    r.hi = nondet_int32();
    return r;
}

void harness(void)
{
    const q31_t a = nondet_int32();
    const q31_t b = nondet_int32();
    const q31_t c = nondet_int32();
    volatile q31_t sink;

#ifdef U_ARITH
    {
        const int64_t x = nondet_int64();
        const uint32_t n = nondet_uint32();
        const q31_range_t r = nondet_range();
        uint64_t phase = (uint64_t)nondet_int64();
        int64_t acc = nondet_int64();

        __CPROVER_assume(n < 63U);
        sink = (q31_t)q31_shift_right(x, n);
        sink = q31_sat(x);
        sink = q31_clamp(x, r);
        sink = q31_add(a, b);
        sink = q31_sub(a, b);
        sink = q31_neg(a);
        sink = q31_abs(a);
        sink = q31_neg_half(a);
        sink = q31_angle_sub(a, b);
        sink = q31_angle_from_phase((uint64_t)x);
        phase = q31_phase_from_angle(a);
        q31_phase_add(&phase, x);
        q31_acc_add(&acc, x);
    }
#endif

#ifdef U_MULS
    {
        const uint32_t n = nondet_uint32();
        uint64_t phase = (uint64_t)nondet_int64();
        int64_t acc = nondet_int64();

        __CPROVER_assume(n < 63U);
        sink = q31_mul(a, b);
        sink = q31_scale(a, b, n);
        q31_phase_add(&phase, q31_wide_mul(a, b));
        q31_acc_add(&acc, q31_wide_mul(a, b));
    }
#endif

#ifdef U_TABLES
    {
        sink = q31_div(a, b);
        sink = q31_sin(a);
        sink = q31_cos(a);
        sink = q31_hypot(a, b);
    }
#endif

#ifdef U_FLOATS
    {
        const q31_input_t input = {nondet_float(), nondet_range()};
        const float x = nondet_float();

        __CPROVER_assume(foc_in_contract(x, input.scale));
        __CPROVER_assume(__CPROVER_isfinitef(input.scale));
        sink = q31_from_float(x, &input);
        {
            /* the three output scales of foc_ctrl_step() */
            volatile float f;

            f = q31_to_float(a, FOC_Q31_TO_DUTY);
            f = q31_to_float(a, FOC_Q31_TO_CURRENT);
            f = q31_to_float(a, FOC_Q31_TO_SPEED);
            (void)f;
        }
    }
#endif

#ifdef U_TRANSFORMS
    {
        const foc_ab_t ab = {a, b};
        const foc_dq_t dq = {a, b};
        const foc_sincos_t sc = foc_sincos(c);
        volatile foc_ab_t o1;
        volatile foc_dq_t o2;
        volatile foc_ab_t o3;

        o1 = foc_clarke(a, b);
        o2 = foc_park(ab, sc);
        o3 = foc_inv_park(dq, sc);
        (void)o1;
        (void)o2;
        (void)o3;
    }
#endif

#ifdef U_MODULATION
    {
        const foc_dq_t dq = {a, b};
        const foc_ab_t ab = {a, b};
        const foc_abc_t abc = {a, b, c};
        volatile foc_dq_t o1;
        volatile foc_abc_t o2;

        sink = foc_voltage_circle(a);
        o1 = foc_limit_voltage(dq, c);
        o1 = foc_bus_compensate(dq, c);
        o2 = foc_inv_clarke(ab);
        o2 = foc_min_max_inject(abc);
        o2 = foc_duties(abc, nondet_bool());
        (void)o1;
        (void)o2;
    }
#endif

#ifdef U_PROTECTION
    {
        foc_protection_t p;
        volatile bool o;

        p.latched = nondet_bool();
        o = foc_over_current(a, b);
        o = foc_protection_step(&p, nondet_bool(), nondet_bool());
        (void)o;
    }
#endif

#ifdef U_PI
    {
        foc_pi_t pi;
        foc_pi_config_t cfg;

        pi.integral = nondet_int64();
        cfg.kp_q31 = nondet_int32();
        cfg.kp_shift = nondet_uint32();
        cfg.ki_ts = nondet_int32();
        __CPROVER_assume(cfg.kp_shift < 63U); /* the controller's gains use shifts 0..31; the function supports up to 62 */
        sink = foc_pi_step(&pi, &cfg, a, nondet_range(), nondet_bool());
    }
#endif

#ifdef U_LOOPS
    {
        foc_startup_t st;
        foc_startup_cmd_t cmd;
        foc_speed_est_t e;
        volatile foc_startup_out_t o;

        st.ramp = nondet_int32();
        st.phase = (uint64_t)nondet_int64();
        st.running = nondet_bool();
        cmd.speed_ref = a;
        cmd.speed_start = b;
        cmd.theta_start = c;
        cmd.active = nondet_bool();
        o = foc_startup_step(&st, &cmd);
        (void)o;

        e.theta_prev = nondet_int32();
        e.primed = nondet_bool();
        e.raw_prev = nondet_int32();
        e.speed = nondet_int32();
        sink = foc_speed_est_step(&e, a);
    }
#endif
    (void)sink;
}

#endif /* FOC_30_UNITS_H */
