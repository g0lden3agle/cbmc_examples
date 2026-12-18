/*
 * foc_20a_hand_glue: every helper foc_ctrl.c (and the pieces of include/foc_wired_hand.h) calls is an UNINTERPRETED
 * FUNCTION: deterministic, a fresh arbitrary result per call, equal to the result of every earlier call with the same
 * arguments. Helpers that read or write state (the speed estimate, the start-up generator, the PIs, the
 * latch) are functions of their arguments AND of the state they read; their result and their new state are both
 * results of the function. So two executions that make the same calls with the same arguments on the same state get
 * the same values, whatever the real helper computes.
 *
 * Tables hold FOC_20_N calls per function (two runs of the step: at most 14 of one kind); one more fails the assertion `uf table capacity` (never silent).
 */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "foc_modulation.h"
#include "foc_pi.h"
#include "foc_protection.h"
#include "foc_speed.h"
#include "foc_transforms.h"
#include "q31.h"

#define FOC_20_N 16U
#define FOC_20_K 8U /* key words */
#define FOC_20_V 5U /* result words */

int64_t nondet_int64(void);

typedef struct
{
    uint64_t key[FOC_20_K];
    uint64_t val[FOC_20_V];
} memo_entry_t;

typedef struct
{
    memo_entry_t e[FOC_20_N];
    unsigned n;
} memo_t;

const uint64_t *memo_get(memo_t *t, const uint64_t *key, unsigned nk, unsigned nv);

/* A fresh result for every call, constrained to equal the result of every earlier call with the same key
 * (Ackermann's reduction of a function to its call sites). Every helper is called unconditionally by the step, so the
 * call count is a constant and the table is addressed concretely. */
const uint64_t *memo_get(memo_t *t, const uint64_t *key, unsigned nk, unsigned nv)
{
    unsigned i;
    unsigned j;
    memo_entry_t *e;

    assert(t->n < FOC_20_N && "uf table capacity");
    e = &t->e[t->n];
    for (j = 0U; j < nk; j++)
    {
        e->key[j] = key[j];
    }
    for (j = 0U; j < nv; j++)
    {
        e->val[j] = (uint64_t)nondet_int64();
    }
    for (i = 0U; i < t->n; i++)
    {
        bool same = true;

        for (j = 0U; j < nk; j++)
        {
            same = same && (t->e[i].key[j] == key[j]);
        }
        for (j = 0U; j < nv; j++)
        {
            __CPROVER_assume(!same || (e->val[j] == t->e[i].val[j]));
        }
    }
    t->n++;
    return e->val;
}

static uint64_t u32(int32_t x) { return (uint64_t)(uint32_t)x; }
static int32_t i32(uint64_t w) { return (int32_t)(uint32_t)w; }
static uint64_t fbits(float f)
{
    union
    {
        float f;
        uint32_t u;
    } x;

    x.f = f;
    return x.u;
}
static float bitsf(uint64_t w)
{
    union
    {
        float f;
        uint32_t u;
    } x;

    x.u = (uint32_t)w;
    return x.f;
}

/* ---- pure Q31 helpers ---------------------------------------------------------------------------------------- */

static memo_t t_from_float, t_to_float, t_add, t_sub, t_neg, t_mul, t_scale;

q31_t q31_from_float(float x, const q31_input_t *input)
{
    const uint64_t k[4] = {fbits(x), fbits(input->scale), u32(input->range.lo), u32(input->range.hi)};

    return i32(memo_get(&t_from_float, k, 4U, 1U)[0]);
}
float q31_to_float(q31_t a, float scale)
{
    const uint64_t k[2] = {u32(a), fbits(scale)};

    return bitsf(memo_get(&t_to_float, k, 2U, 1U)[0]);
}
q31_t q31_add(q31_t a, q31_t b)
{
    const uint64_t k[2] = {u32(a), u32(b)};

    return i32(memo_get(&t_add, k, 2U, 1U)[0]);
}
q31_t q31_sub(q31_t a, q31_t b)
{
    const uint64_t k[2] = {u32(a), u32(b)};

    return i32(memo_get(&t_sub, k, 2U, 1U)[0]);
}
q31_t q31_neg(q31_t a)
{
    const uint64_t k[1] = {u32(a)};

    return i32(memo_get(&t_neg, k, 1U, 1U)[0]);
}
q31_t q31_mul(q31_t a, q31_t b)
{
    const uint64_t k[2] = {u32(a), u32(b)};

    return i32(memo_get(&t_mul, k, 2U, 1U)[0]);
}
q31_t q31_scale(q31_t a, q31_t g, uint32_t shift)
{
    const uint64_t k[3] = {u32(a), u32(g), shift};

    return i32(memo_get(&t_scale, k, 3U, 1U)[0]);
}

/* ---- pure module functions ---------------------------------------------------------------------------------- */

static memo_t t_sincos, t_clarke, t_park, t_inv_park, t_limit, t_bus, t_circle, t_inv_clarke, t_inject, t_duties,
    t_over;

foc_sincos_t foc_sincos(q31_t angle)
{
    const uint64_t k[1] = {u32(angle)};
    const uint64_t *v = memo_get(&t_sincos, k, 1U, 2U);
    foc_sincos_t r;

    r.sin = i32(v[0]);
    r.cos = i32(v[1]);
    return r;
}
foc_ab_t foc_clarke(q31_t ia, q31_t ib)
{
    const uint64_t k[2] = {u32(ia), u32(ib)};
    const uint64_t *v = memo_get(&t_clarke, k, 2U, 2U);
    foc_ab_t r;

    r.alpha = i32(v[0]);
    r.beta = i32(v[1]);
    return r;
}
foc_dq_t foc_park(foc_ab_t in, foc_sincos_t sc)
{
    const uint64_t k[4] = {u32(in.alpha), u32(in.beta), u32(sc.sin), u32(sc.cos)};
    const uint64_t *v = memo_get(&t_park, k, 4U, 2U);
    foc_dq_t r;

    r.d = i32(v[0]);
    r.q = i32(v[1]);
    return r;
}
foc_ab_t foc_inv_park(foc_dq_t in, foc_sincos_t sc)
{
    const uint64_t k[4] = {u32(in.d), u32(in.q), u32(sc.sin), u32(sc.cos)};
    const uint64_t *v = memo_get(&t_inv_park, k, 4U, 2U);
    foc_ab_t r;

    r.alpha = i32(v[0]);
    r.beta = i32(v[1]);
    return r;
}
foc_dq_t foc_limit_voltage(foc_dq_t v, q31_t radius)
{
    const uint64_t k[3] = {u32(v.d), u32(v.q), u32(radius)};
    const uint64_t *w = memo_get(&t_limit, k, 3U, 2U);
    foc_dq_t r;

    r.d = i32(w[0]);
    r.q = i32(w[1]);
    return r;
}
foc_dq_t foc_bus_compensate(foc_dq_t v, q31_t radius)
{
    const uint64_t k[3] = {u32(v.d), u32(v.q), u32(radius)};
    const uint64_t *w = memo_get(&t_bus, k, 3U, 2U);
    foc_dq_t r;

    r.d = i32(w[0]);
    r.q = i32(w[1]);
    return r;
}
q31_t foc_voltage_circle(q31_t vdc)
{
    const uint64_t k[1] = {u32(vdc)};

    return i32(memo_get(&t_circle, k, 1U, 1U)[0]);
}
foc_abc_t foc_inv_clarke(foc_ab_t in)
{
    const uint64_t k[2] = {u32(in.alpha), u32(in.beta)};
    const uint64_t *v = memo_get(&t_inv_clarke, k, 2U, 3U);
    foc_abc_t r;

    r.a = i32(v[0]);
    r.b = i32(v[1]);
    r.c = i32(v[2]);
    return r;
}
foc_abc_t foc_min_max_inject(foc_abc_t m)
{
    const uint64_t k[3] = {u32(m.a), u32(m.b), u32(m.c)};
    const uint64_t *v = memo_get(&t_inject, k, 3U, 3U);
    foc_abc_t r;

    r.a = i32(v[0]);
    r.b = i32(v[1]);
    r.c = i32(v[2]);
    return r;
}
foc_abc_t foc_duties(foc_abc_t m, bool active)
{
    const uint64_t k[4] = {u32(m.a), u32(m.b), u32(m.c), active ? 1U : 0U};
    const uint64_t *v = memo_get(&t_duties, k, 4U, 3U);
    foc_abc_t r;

    r.a = i32(v[0]);
    r.b = i32(v[1]);
    r.c = i32(v[2]);
    return r;
}
bool foc_over_current(q31_t id, q31_t iq)
{
    const uint64_t k[2] = {u32(id), u32(iq)};

    return (memo_get(&t_over, k, 2U, 1U)[0] & 1U) != 0U;
}

/* ---- helpers with state: result and new state are functions of the arguments and the old state ----------------- */

static memo_t t_protection, t_pi, t_startup, t_speed;

bool foc_protection_step(foc_protection_t *p, bool enable, bool over_current)
{
    const uint64_t k[3] = {p->latched ? 1U : 0U, enable ? 1U : 0U, over_current ? 1U : 0U};
    const uint64_t *v = memo_get(&t_protection, k, 3U, 2U);

    p->latched = (v[0] & 1U) != 0U;
    return (v[1] & 1U) != 0U;
}
q31_t foc_pi_step(foc_pi_t *pi, const foc_pi_config_t *cfg, q31_t err, q31_range_t limits, bool enable)
{
    const uint64_t k[8] = {(uint64_t)pi->integral, u32(cfg->kp_q31), cfg->kp_shift, u32(cfg->ki_ts),
                           u32(err),               u32(limits.lo),   u32(limits.hi), enable ? 1U : 0U};
    const uint64_t *v = memo_get(&t_pi, k, 8U, 2U);

    pi->integral = (int64_t)v[0];
    return i32(v[1]);
}
foc_startup_out_t foc_startup_step(foc_startup_t *s, const foc_startup_cmd_t *cmd)
{
    const uint64_t k[7] = {u32(s->ramp),       s->phase,           s->running ? 1U : 0U, u32(cmd->speed_ref),
                           u32(cmd->speed_start), u32(cmd->theta_start), cmd->active ? 1U : 0U};
    const uint64_t *v = memo_get(&t_startup, k, 7U, 5U);
    foc_startup_out_t r;

    s->ramp = i32(v[0]);
    s->phase = v[1];
    s->running = (v[2] & 1U) != 0U;
    r.speed_ref = i32(v[3]);
    r.angle = i32(v[4]);
    return r;
}
q31_t foc_speed_est_step(foc_speed_est_t *e, q31_t theta_enc)
{
    const uint64_t k[5] = {u32(e->theta_prev), e->primed ? 1U : 0U, u32(e->raw_prev), u32(e->speed), u32(theta_enc)};
    const uint64_t *v = memo_get(&t_speed, k, 5U, 5U);

    e->theta_prev = i32(v[0]);
    e->primed = (v[1] & 1U) != 0U;
    e->raw_prev = i32(v[2]);
    e->speed = i32(v[3]);
    return i32(v[4]);
}

void foc_startup_init(foc_startup_t *s) { (void)s; }
void foc_speed_est_init(foc_speed_est_t *e) { (void)e; }
void foc_pi_init(foc_pi_t *pi) { (void)pi; }
void foc_protection_init(foc_protection_t *p) { (void)p; }
