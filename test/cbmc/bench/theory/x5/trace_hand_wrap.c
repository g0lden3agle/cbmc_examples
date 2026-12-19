/* X5: linker wrappers (-Wl,--wrap=<f>) around the hand helpers of hand-code/foc (q31.c, foc_*.c).
 * Every call from ANOTHER object file (the harness TU with foc_ctrl.c / the hc_* pieces, foc_transforms.c,
 * foc_modulation.c, foc_pi.c, foc_speed.c, ...) goes through a wrapper that records arguments, the wide
 * pre-rescale / pre-saturation value where there is one, and the result, keyed by the call site (return address).
 * Calls inside q31.c itself (q31_add -> q31_sat, q31_mul -> q31_shift_right, ...) are NOT wrapped (--wrap only
 * redirects undefined references), so they appear only through the wrapped outer call. */
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "foc_modulation.h"
#include "foc_pi.h"
#include "foc_protection.h"
#include "foc_speed.h"
#include "foc_transforms.h"
#include "q31.h"
#include "trace_rt.h"

#define SITE __builtin_return_address(0)
#define R(tag, slot, v) tr_rec("hand:" tag, site, slot, (int64_t)(v))
#define NI __attribute__((noinline))

static int64_t fixop(q31_t a) { return (a == INT32_MIN) ? -(int64_t)INT32_MAX : (int64_t)a; }

/* ---- q31.c ---- */
int64_t __real_q31_shift_right(int64_t x, uint32_t n);
NI int64_t __wrap_q31_shift_right(int64_t x, uint32_t n)
{
    const void *site = SITE;
    const int64_t r = __real_q31_shift_right(x, n);
    R("q31_shift_right", "x", x);
    R("q31_shift_right", "n", n);
    R("q31_shift_right", "ret", r);
    return r;
}
q31_t __real_q31_sat(int64_t x);
NI q31_t __wrap_q31_sat(int64_t x)
{
    const void *site = SITE;
    const q31_t r = __real_q31_sat(x);
    R("q31_sat", "x", x);
    R("q31_sat", "ret", r);
    R("q31_sat", "satflag", (int64_t)r != x);
    return r;
}
q31_t __real_q31_clamp(int64_t x, q31_range_t range);
NI q31_t __wrap_q31_clamp(int64_t x, q31_range_t range)
{
    const void *site = SITE;
    const q31_t r = __real_q31_clamp(x, range);
    R("q31_clamp", "x", x);
    R("q31_clamp", "lo", range.lo);
    R("q31_clamp", "hi", range.hi);
    R("q31_clamp", "ret", r);
    R("q31_clamp", "satflag", (int64_t)r != x);
    return r;
}
#define BIN_SAT(name, op)                                                                                              \
    q31_t __real_##name(q31_t a, q31_t b);                                                                             \
    NI q31_t __wrap_##name(q31_t a, q31_t b)                                                                           \
    {                                                                                                                  \
        const void *site = SITE;                                                                                       \
        const q31_t r = __real_##name(a, b);                                                                           \
        const int64_t w = (int64_t)a op(int64_t) b;                                                                    \
        R(#name, "a", a);                                                                                              \
        R(#name, "b", b);                                                                                              \
        R(#name, "wide", w);                                                                                           \
        R(#name, "ret", r);                                                                                            \
        R(#name, "satflag", (int64_t)r != w);                                                                          \
        return r;                                                                                                      \
    }
BIN_SAT(q31_add, +)
BIN_SAT(q31_sub, -)
#define UN(name)                                                                                                       \
    q31_t __real_##name(q31_t a);                                                                                      \
    NI q31_t __wrap_##name(q31_t a)                                                                                    \
    {                                                                                                                  \
        const void *site = SITE;                                                                                       \
        const q31_t r = __real_##name(a);                                                                              \
        R(#name, "a", a);                                                                                              \
        R(#name, "ret", r);                                                                                            \
        return r;                                                                                                      \
    }
UN(q31_neg)
UN(q31_abs)
UN(q31_neg_half)
UN(q31_sin)
UN(q31_cos)
q31_t __real_q31_mul(q31_t a, q31_t b);
NI q31_t __wrap_q31_mul(q31_t a, q31_t b)
{
    const void *site = SITE;
    const q31_t r = __real_q31_mul(a, b);
    R("q31_mul", "a", a);
    R("q31_mul", "b", b);
    R("q31_mul", "wide", fixop(a) * fixop(b)); /* the int64 product before >> 31 (INT32_MIN operands fixed up) */
    R("q31_mul", "ret", r);
    return r;
}
q31_t __real_q31_scale(q31_t a, q31_t g, uint32_t shift);
NI q31_t __wrap_q31_scale(q31_t a, q31_t g, uint32_t shift)
{
    const void *site = SITE;
    const q31_t r = __real_q31_scale(a, g, shift);
    const int64_t w = (int64_t)a * (int64_t)g;
    R("q31_scale", "a", a);
    R("q31_scale", "g", g);
    R("q31_scale", "shift", shift);
    R("q31_scale", "wide", w); /* before >> shift */
    R("q31_scale", "shifted", w >> shift);
    R("q31_scale", "ret", r);
    R("q31_scale", "satflag", (int64_t)r != (w >> shift));
    return r;
}
q31_t __real_q31_div(q31_t num, q31_t den);
NI q31_t __wrap_q31_div(q31_t num, q31_t den)
{
    const void *site = SITE;
    const q31_t r = __real_q31_div(num, den);
    R("q31_div", "num", num);
    R("q31_div", "den", den);
    R("q31_div", "ret", r);
    R("q31_div", "satflag", (num == 0 && den == 0) || (llabs((long long)num) >= llabs((long long)den)));
    return r;
}
q31_t __real_q31_hypot(q31_t a, q31_t b);
NI q31_t __wrap_q31_hypot(q31_t a, q31_t b)
{
    const void *site = SITE;
    const q31_t r = __real_q31_hypot(a, b);
    const uint64_t sq = (uint64_t)((int64_t)a * a) + (uint64_t)((int64_t)b * b);
    R("q31_hypot", "a", a);
    R("q31_hypot", "b", b);
    R("q31_hypot", "sumsq", (int64_t)sq); /* Q62, before / 2^31 */
    R("q31_hypot", "ret", r);
    return r;
}
#define BIN(name)                                                                                                      \
    q31_t __real_##name(q31_t a, q31_t b);                                                                             \
    NI q31_t __wrap_##name(q31_t a, q31_t b)                                                                           \
    {                                                                                                                  \
        const void *site = SITE;                                                                                       \
        const q31_t r = __real_##name(a, b);                                                                           \
        R(#name, "a", a);                                                                                              \
        R(#name, "b", b);                                                                                              \
        R(#name, "ret", r);                                                                                            \
        return r;                                                                                                      \
    }
BIN(q31_angle_sub)
q31_t __real_q31_angle_from_phase(uint64_t phase);
NI q31_t __wrap_q31_angle_from_phase(uint64_t phase)
{
    const void *site = SITE;
    const q31_t r = __real_q31_angle_from_phase(phase);
    R("q31_angle_from_phase", "phase", phase);
    R("q31_angle_from_phase", "ret", r);
    return r;
}
uint64_t __real_q31_phase_from_angle(q31_t angle);
NI uint64_t __wrap_q31_phase_from_angle(q31_t angle)
{
    const void *site = SITE;
    const uint64_t r = __real_q31_phase_from_angle(angle);
    R("q31_phase_from_angle", "angle", angle);
    R("q31_phase_from_angle", "ret", r);
    return r;
}
int64_t __real_q31_wide_mul(q31_t a, q31_t b);
NI int64_t __wrap_q31_wide_mul(q31_t a, q31_t b)
{
    const void *site = SITE;
    const int64_t r = __real_q31_wide_mul(a, b);
    R("q31_wide_mul", "a", a);
    R("q31_wide_mul", "b", b);
    R("q31_wide_mul", "ret", r);
    return r;
}
void __real_q31_phase_add(uint64_t *phase, int64_t term);
NI void __wrap_q31_phase_add(uint64_t *phase, int64_t term)
{
    const void *site = SITE;
    R("q31_phase_add", "before", *phase);
    __real_q31_phase_add(phase, term);
    R("q31_phase_add", "term", term);
    R("q31_phase_add", "after", *phase);
}
void __real_q31_acc_add(int64_t *acc, int64_t term);
NI void __wrap_q31_acc_add(int64_t *acc, int64_t term)
{
    const void *site = SITE;
    R("q31_acc_add", "before", *acc);
    __real_q31_acc_add(acc, term);
    R("q31_acc_add", "term", term);
    R("q31_acc_add", "after", *acc);
}
q31_t __real_q31_from_float(float x, const q31_input_t *input);
NI q31_t __wrap_q31_from_float(float x, const q31_input_t *input)
{
    const void *site = SITE;
    const q31_t r = __real_q31_from_float(x, input);
    R("q31_from_float", "x_bits", tr_fbits(x));
    R("q31_from_float", "ret", r);
    return r;
}
float __real_q31_to_float(q31_t a, float scale);
NI float __wrap_q31_to_float(q31_t a, float scale)
{
    const void *site = SITE;
    const float r = __real_q31_to_float(a, scale);
    R("q31_to_float", "a", a);
    R("q31_to_float", "ret_bits", tr_fbits(r));
    return r;
}

/* ---- foc_*.c (the functions the hc_* pieces of include/foc_wired_hand.h call; their results ARE the hc_* results,
 * except hc_vd / hc_vq, whose result is the last wrapped q31_add in the harness TU) ---- */
foc_ab_t __real_foc_clarke(q31_t ia, q31_t ib);
NI foc_ab_t __wrap_foc_clarke(q31_t ia, q31_t ib)
{
    const void *site = SITE;
    const foc_ab_t r = __real_foc_clarke(ia, ib);
    R("foc_clarke", "alpha", r.alpha);
    R("foc_clarke", "beta", r.beta);
    return r;
}
foc_sincos_t __real_foc_sincos(q31_t angle);
NI foc_sincos_t __wrap_foc_sincos(q31_t angle)
{
    const void *site = SITE;
    const foc_sincos_t r = __real_foc_sincos(angle);
    R("foc_sincos", "sin", r.sin);
    R("foc_sincos", "cos", r.cos);
    return r;
}
foc_dq_t __real_foc_park(foc_ab_t in, foc_sincos_t sc);
NI foc_dq_t __wrap_foc_park(foc_ab_t in, foc_sincos_t sc)
{
    const void *site = SITE;
    const foc_dq_t r = __real_foc_park(in, sc);
    R("foc_park", "d", r.d);
    R("foc_park", "q", r.q);
    return r;
}
foc_ab_t __real_foc_inv_park(foc_dq_t in, foc_sincos_t sc);
NI foc_ab_t __wrap_foc_inv_park(foc_dq_t in, foc_sincos_t sc)
{
    const void *site = SITE;
    const foc_ab_t r = __real_foc_inv_park(in, sc);
    R("foc_inv_park", "alpha", r.alpha);
    R("foc_inv_park", "beta", r.beta);
    return r;
}
q31_t __real_foc_voltage_circle(q31_t vdc);
NI q31_t __wrap_foc_voltage_circle(q31_t vdc)
{
    const void *site = SITE;
    const q31_t r = __real_foc_voltage_circle(vdc);
    R("foc_voltage_circle", "ret", r);
    return r;
}
#define DQ_R(name)                                                                                                     \
    foc_dq_t __real_##name(foc_dq_t v, q31_t radius);                                                                  \
    NI foc_dq_t __wrap_##name(foc_dq_t v, q31_t radius)                                                                \
    {                                                                                                                  \
        const void *site = SITE;                                                                                       \
        const foc_dq_t r = __real_##name(v, radius);                                                                   \
        R(#name, "d", r.d);                                                                                            \
        R(#name, "q", r.q);                                                                                            \
        return r;                                                                                                      \
    }
DQ_R(foc_limit_voltage)
DQ_R(foc_bus_compensate)
foc_abc_t __real_foc_inv_clarke(foc_ab_t in);
NI foc_abc_t __wrap_foc_inv_clarke(foc_ab_t in)
{
    const void *site = SITE;
    const foc_abc_t r = __real_foc_inv_clarke(in);
    R("foc_inv_clarke", "a", r.a);
    R("foc_inv_clarke", "b", r.b);
    R("foc_inv_clarke", "c", r.c);
    return r;
}
foc_abc_t __real_foc_min_max_inject(foc_abc_t m);
NI foc_abc_t __wrap_foc_min_max_inject(foc_abc_t m)
{
    const void *site = SITE;
    const foc_abc_t r = __real_foc_min_max_inject(m);
    R("foc_min_max_inject", "a", r.a);
    R("foc_min_max_inject", "b", r.b);
    R("foc_min_max_inject", "c", r.c);
    return r;
}
foc_abc_t __real_foc_duties(foc_abc_t m, bool active);
NI foc_abc_t __wrap_foc_duties(foc_abc_t m, bool active)
{
    const void *site = SITE;
    const foc_abc_t r = __real_foc_duties(m, active);
    R("foc_duties", "a", r.a);
    R("foc_duties", "b", r.b);
    R("foc_duties", "c", r.c);
    return r;
}
q31_t __real_foc_pi_step(foc_pi_t *pi, const foc_pi_config_t *cfg, q31_t err, q31_range_t limits, bool enable);
NI q31_t __wrap_foc_pi_step(foc_pi_t *pi, const foc_pi_config_t *cfg, q31_t err, q31_range_t limits, bool enable)
{
    const void *site = SITE;
    const int64_t before = pi->integral;
    const q31_t r = __real_foc_pi_step(pi, cfg, err, limits, enable);
    R("foc_pi_step", "err", err);
    R("foc_pi_step", "lo", limits.lo);
    R("foc_pi_step", "hi", limits.hi);
    R("foc_pi_step", "enable", enable);
    R("foc_pi_step", "integral_before", before);
    R("foc_pi_step", "integral_after", pi->integral);
    R("foc_pi_step", "ret", r);
    return r;
}
bool __real_foc_over_current(q31_t id, q31_t iq);
NI bool __wrap_foc_over_current(q31_t id, q31_t iq)
{
    const void *site = SITE;
    const bool r = __real_foc_over_current(id, iq);
    R("foc_over_current", "ret", r);
    return r;
}
bool __real_foc_protection_step(foc_protection_t *p, bool enable, bool over_current);
NI bool __wrap_foc_protection_step(foc_protection_t *p, bool enable, bool over_current)
{
    const void *site = SITE;
    const bool r = __real_foc_protection_step(p, enable, over_current);
    R("foc_protection_step", "ret", r);
    R("foc_protection_step", "latched_after", p->latched);
    return r;
}
q31_t __real_foc_speed_est_step(foc_speed_est_t *e, q31_t theta_enc);
NI q31_t __wrap_foc_speed_est_step(foc_speed_est_t *e, q31_t theta_enc)
{
    const void *site = SITE;
    const q31_t r = __real_foc_speed_est_step(e, theta_enc);
    R("foc_speed_est_step", "ret", r);
    R("foc_speed_est_step", "theta_prev_after", e->theta_prev);
    R("foc_speed_est_step", "primed_after", e->primed);
    R("foc_speed_est_step", "raw_prev_after", e->raw_prev);
    R("foc_speed_est_step", "speed_after", e->speed);
    return r;
}
foc_startup_out_t __real_foc_startup_step(foc_startup_t *s, const foc_startup_cmd_t *cmd);
NI foc_startup_out_t __wrap_foc_startup_step(foc_startup_t *s, const foc_startup_cmd_t *cmd)
{
    const void *site = SITE;
    const foc_startup_out_t r = __real_foc_startup_step(s, cmd);
    R("foc_startup_step", "speed_ref", r.speed_ref);
    R("foc_startup_step", "angle", r.angle);
    R("foc_startup_step", "ramp_after", s->ramp);
    R("foc_startup_step", "phase_after", s->phase);
    R("foc_startup_step", "running_after", s->running);
    return r;
}
