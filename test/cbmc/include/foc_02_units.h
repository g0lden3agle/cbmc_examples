/*
 * Shared units of the foc_02* proofs (the proof dirs select units with U_* macros before including this file).
 *
 * Block-level equivalence: each hand-code helper in hand-code/foc/q31.c
 * against the X2C library block it replaces, for all inputs (and all block
 * parameters, where the block has any).
 *
 *   q31_mul(a, b)            == Mult_FiP32 (any a, b; incl. the INT32_MIN fix-up)
 *   q31_scale(a, g, s)       == Gain_FiP32 (any gain g, any shift s <= 62)
 *   q31_neg_half(a)          == Gain_FiP32 with gain -2^30, shift 31
 *   q31_neg(a)               == Negation_FiP32
 *   q31_add / q31_sub        == Add_FiP32 / Sub_FiP32
 *   q31_clamp(a, {lo, hi})   == Saturation_FiP32 (any lo, hi)
 *   q31_div(n, d)            == Div_FiP32
 *   q31_hypot(a, b)          == L2Norm_FiP32 (not both INT32_MIN)
 *   q31_sin / q31_cos        == Sin_FiP32 / Cos_FiP32
 *   q31_from_float(x, {s, r}) == Real2Int_Float32_FiP32 then Saturation_FiP32
 *                               (finite x, |x s| < 2^63, -INT32_MAX <= lo <= hi <= INT32_MAX)
 *   q31_to_float(a, s)       == Int2Real_FiP32_Float32
 *   q31_angle_sub(a, b)      == uSub_FiP32
 *   q31_phase_*, q31_angle_from_phase == uI_FiP32 (enabled, SFR0 = 31)
 *
 * Which units run is selected by the U_* macros (none defined: all of them).
 */
#ifndef FOC_02_UNITS_H
#define FOC_02_UNITS_H

#include <assert.h>
#include <stdbool.h>

#include "Add_FiP32.h"
#include "Cos_FiP32.h"
#include "Div_FiP32.h"
#include "Gain_FiP32.h"
#include "Int2Real_FiP32_Float32.h"
#include "L2Norm_FiP32.h"
#include "Mult_FiP32.h"
#include "Negation_FiP32.h"
#include "Real2Int_Float32_FiP32.h"
#include "Saturation_FiP32.h"
#include "Sin_FiP32.h"
#include "Sub_FiP32.h"
#include "uI_FiP32.h"
#include "uSub_FiP32.h"

#include "foc_contract.h"
#include "q31.h"

int64_t nondet_int64(void);
uint32_t nondet_uint32(void);
_Bool nondet_bool(void);

#if !defined(U_MUL) && !defined(U_GAIN) && !defined(U_ADDSUB) && !defined(U_SAT) && !defined(U_DIV) && \
    !defined(U_HYPOT) && !defined(U_TRIG) && !defined(U_FLOAT) && !defined(U_FLOAT_IN) && !defined(U_FLOAT_OUT) && !defined(U_UI)
#define U_MUL
#define U_GAIN
#define U_ADDSUB
#define U_SAT
#define U_DIV
#define U_HYPOT
#define U_TRIG
#define U_FLOAT
#define U_UI
#endif

void harness(void)
{
    const int32_t a = nondet_int32();
    const int32_t b = nondet_int32();

#ifdef U_MUL
    {
        MULT_FIP32 blk = {0};
        int32_t x = a;
        int32_t y = b;

        blk.In1 = &x;
        blk.In2 = &y;
        Mult_FiP32_Update(&blk);
        assert(blk.Out == q31_mul(a, b));
    }
#endif

#ifdef U_GAIN
    {
        GAIN_FIP32 blk = {0};
        const int32_t g = nondet_int32();
        const uint32_t s = nondet_uint32();
        int32_t x = a;

        __CPROVER_assume(s <= 62U);
        blk.In = &x;
        blk.V = g;
        blk.sfr = (uint8)s;
        Gain_FiP32_Update(&blk);
        assert(blk.Out == q31_scale(a, g, s));

        /* the gain -0.5 as a shift */
        blk.V = -1073741824;
        blk.sfr = 31u;
        Gain_FiP32_Update(&blk);
        assert(blk.Out == q31_neg_half(a));
    }
#endif

#ifdef U_ADDSUB
    {
        ADD_FIP32 add = {0};
        SUB_FIP32 sub = {0};
        NEGATION_FIP32 neg = {0};
        int32_t x = a;
        int32_t y = b;

        add.In1 = &x;
        add.In2 = &y;
        Add_FiP32_Update(&add);
        assert(add.Out == q31_add(a, b));
        assert(add.Out != INT32_MIN); /* saturates to +-INT32_MAX: no L2Norm input of the step is INT32_MIN */

        sub.Plus = &x;
        sub.Minus = &y;
        Sub_FiP32_Update(&sub);
        assert(sub.Out == q31_sub(a, b));
        assert(sub.Out != INT32_MIN);

        neg.In = &x;
        Negation_FiP32_Update(&neg);
        assert(neg.Out == q31_neg(a));
    }
#endif

#ifdef U_SAT
    {
        SATURATION_FIP32 blk = {0};
        const q31_range_t r = {nondet_int32(), nondet_int32()};
        int32_t x = a;

        blk.In = &x;
        blk.max = r.hi;
        blk.min = r.lo;
        Saturation_FiP32_Update(&blk);
        assert(blk.Out == q31_clamp((int64_t)a, r));
    }
#endif

#ifdef U_DIV
    {
        DIV_FIP32 blk = {0};
        int32_t x = a;
        int32_t y = b;

        blk.Num = &x;
        blk.Den = &y;
        Div_FiP32_Update(&blk);
        assert(blk.Out == q31_div(a, b));
    }
#endif

#ifdef U_HYPOT
    {
        L2NORM_FIP32 blk = {0};
        int32_t x = a;
        int32_t y = b;

        /* the one difference: both INT32_MIN overflows the model's int64 sum of squares. Every L2Norm input in
         * the model is a saturated (never INT32_MIN) signal. */
        __CPROVER_assume(!((a == INT32_MIN) && (b == INT32_MIN)));
        blk.u1 = &x;
        blk.u2 = &y;
        L2Norm_FiP32_Update(&blk);
        assert(blk.Out == q31_hypot(a, b));
    }
#endif

#ifdef U_TRIG
    {
        SIN_FIP32 s = {0};
        COS_FIP32 c = {0};
        int32_t x = a;

        s.In = &x;
        Sin_FiP32_Update(&s);
        assert(s.Out == q31_sin(a));

        c.In = &x;
        Cos_FiP32_Update(&c);
        assert(c.Out == q31_cos(a));
    }
#endif

#if defined(U_FLOAT) || defined(U_FLOAT_IN) || defined(U_FLOAT_OUT)
    {
        REAL2INT_FLOAT32_FIP32 r2i = {0};
        SATURATION_FIP32 sat = {0};
        INT2REAL_FIP32_FLOAT32 i2r = {0};
        const float scale = nondet_float();
        float x = nondet_float();
        const q31_input_t input = {scale, {nondet_int32(), nondet_int32()}};
        int32_t q = a;

        __CPROVER_assume(foc_in_contract(x, scale));
        __CPROVER_assume(input.range.lo >= -INT32_MAX);
        __CPROVER_assume(input.range.hi <= INT32_MAX);
        __CPROVER_assume(input.range.lo <= input.range.hi);

#if defined(U_FLOAT) || defined(U_FLOAT_IN)
        r2i.In = &x;
        r2i.scale = scale;
        Real2Int_Float32_FiP32_Update(&r2i);
        sat.In = &r2i.Out;
        sat.max = input.range.hi;
        sat.min = input.range.lo;
        Saturation_FiP32_Update(&sat);
        assert(sat.Out == q31_from_float(x, &input));
#endif

#if defined(U_FLOAT) || defined(U_FLOAT_OUT)
        i2r.In = &q;
        i2r.scale = scale;
        Int2Real_FiP32_Float32_Update(&i2r);
        {
            const float ref = q31_to_float(a, scale);
            union
            {
                float f;
                uint32_t u;
            } p, m;

            p.f = i2r.Out;
            m.f = ref;
            assert(p.u == m.u);
        }
#endif
    }
#endif

#ifdef U_UI
    {
        USUB_FIP32 usub = {0};
        UI_FIP32 ui = {0};
        int32_t x = a;
        int32_t y = b;
        int32_t init = nondet_int32();
        int32_t in = nondet_int32();
        bool enable = true;
        uint64_t phase;

        /* uSub: angle difference modulo 2^32 */
        usub.Plus = &x;
        usub.Minus = &y;
        uSub_FiP32_Update(&usub);
        assert(usub.Out == q31_angle_sub(a, b));

        /* uI, enabled, SFR0 = 31 (all Ki Ts are Q31): first sample and later samples */
        ui.In = &in;
        ui.Init = &init;
        ui.Enable = &enable;
        ui.b0 = nondet_int32();
        ui.sfr = 31u;
        ui.i_old = nondet_int64();
        ui.enable_old = nondet_bool();
        phase = ui.enable_old ? (uint64_t)ui.i_old : q31_phase_from_angle(init);
        {
            const q31_t out = q31_angle_from_phase(phase);
            const q31_t b0 = ui.b0;

            q31_phase_add(&phase, q31_wide_mul(b0, in));
            uI_FiP32_Update(&ui);
            assert(ui.Out == out);
            assert((uint64_t)ui.i_old == phase);
            assert(ui.enable_old);
        }
    }
#endif
}

#endif /* FOC_02_UNITS_H */
