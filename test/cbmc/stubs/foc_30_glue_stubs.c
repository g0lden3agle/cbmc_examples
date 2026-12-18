/*
 * Callee stubs for foc_30i_ub_glue: every function foc_ctrl.c calls returns an arbitrary value and leaves whatever it
 * writes through a pointer arbitrary. The hand-code modules themselves are covered by foc_30a..h for every argument.
 * (The one structural fact: q31_from_float returns a value inside the range it is given, which foc_ctrl.c's glue does
 * not rely on for freedom from undefined behaviour either; it is kept arbitrary.)
 */
#include <stdbool.h>
#include <stdint.h>

#include "foc_modulation.h"
#include "foc_pi.h"
#include "foc_protection.h"
#include "foc_speed.h"
#include "foc_transforms.h"
#include "q31.h"

int32_t nondet_int32(void);
int64_t nondet_int64(void);
_Bool nondet_bool(void);

q31_t q31_from_float(float x, const q31_input_t *input)
{
    (void)x;
    (void)input;
    return nondet_int32();
}
float q31_to_float(q31_t a, float scale)
{
    (void)a;
    (void)scale;
    return 0.0f;
}
q31_t q31_add(q31_t a, q31_t b)
{
    (void)a;
    (void)b;
    return nondet_int32();
}
q31_t q31_sub(q31_t a, q31_t b)
{
    (void)a;
    (void)b;
    return nondet_int32();
}
q31_t q31_neg(q31_t a)
{
    (void)a;
    return nondet_int32();
}
q31_t q31_mul(q31_t a, q31_t b)
{
    (void)a;
    (void)b;
    return nondet_int32();
}
q31_t q31_scale(q31_t a, q31_t g, uint32_t shift)
{
    (void)a;
    (void)g;
    (void)shift;
    return nondet_int32();
}
foc_sincos_t foc_sincos(q31_t angle)
{
    foc_sincos_t r;

    (void)angle;
    r.sin = nondet_int32();
    r.cos = nondet_int32();
    return r;
}
foc_ab_t foc_clarke(q31_t ia, q31_t ib)
{
    foc_ab_t r;

    (void)ia;
    (void)ib;
    r.alpha = nondet_int32();
    r.beta = nondet_int32();
    return r;
}
foc_dq_t foc_park(foc_ab_t in, foc_sincos_t sc)
{
    foc_dq_t r;

    (void)in;
    (void)sc;
    r.d = nondet_int32();
    r.q = nondet_int32();
    return r;
}
foc_ab_t foc_inv_park(foc_dq_t in, foc_sincos_t sc)
{
    foc_ab_t r;

    (void)in;
    (void)sc;
    r.alpha = nondet_int32();
    r.beta = nondet_int32();
    return r;
}
foc_dq_t foc_limit_voltage(foc_dq_t v, q31_t radius)
{
    foc_dq_t r;

    (void)v;
    (void)radius;
    r.d = nondet_int32();
    r.q = nondet_int32();
    return r;
}
foc_dq_t foc_bus_compensate(foc_dq_t v, q31_t radius)
{
    foc_dq_t r;

    (void)v;
    (void)radius;
    r.d = nondet_int32();
    r.q = nondet_int32();
    return r;
}
q31_t foc_voltage_circle(q31_t vdc)
{
    (void)vdc;
    return nondet_int32();
}
foc_abc_t foc_inv_clarke(foc_ab_t in)
{
    foc_abc_t r;

    (void)in;
    r.a = nondet_int32();
    r.b = nondet_int32();
    r.c = nondet_int32();
    return r;
}
foc_abc_t foc_min_max_inject(foc_abc_t m)
{
    foc_abc_t r;

    (void)m;
    r.a = nondet_int32();
    r.b = nondet_int32();
    r.c = nondet_int32();
    return r;
}
foc_abc_t foc_duties(foc_abc_t m, bool active)
{
    foc_abc_t r;

    (void)m;
    (void)active;
    r.a = nondet_int32();
    r.b = nondet_int32();
    r.c = nondet_int32();
    return r;
}
bool foc_over_current(q31_t id, q31_t iq)
{
    (void)id;
    (void)iq;
    return nondet_bool();
}
bool foc_protection_step(foc_protection_t *p, bool enable, bool over_current)
{
    (void)enable;
    (void)over_current;
    p->latched = nondet_bool();
    return nondet_bool();
}
q31_t foc_pi_step(foc_pi_t *pi, const foc_pi_config_t *cfg, q31_t err, q31_range_t limits, bool enable)
{
    (void)cfg;
    (void)err;
    (void)limits;
    (void)enable;
    pi->integral = nondet_int64();
    return nondet_int32();
}
foc_startup_out_t foc_startup_step(foc_startup_t *s, const foc_startup_cmd_t *cmd)
{
    foc_startup_out_t r;

    (void)cmd;
    s->ramp = nondet_int32();
    s->phase = (uint64_t)nondet_int64();
    s->running = nondet_bool();
    r.speed_ref = nondet_int32();
    r.angle = nondet_int32();
    return r;
}
q31_t foc_speed_est_step(foc_speed_est_t *e, q31_t theta_enc)
{
    (void)theta_enc;
    e->theta_prev = nondet_int32();
    e->primed = nondet_bool();
    e->raw_prev = nondet_int32();
    e->speed = nondet_int32();
    return nondet_int32();
}
void foc_startup_init(foc_startup_t *s) { (void)s; }
void foc_speed_est_init(foc_speed_est_t *e) { (void)e; }
void foc_pi_init(foc_pi_t *pi) { (void)pi; }
void foc_protection_init(foc_protection_t *p) { (void)p; }
