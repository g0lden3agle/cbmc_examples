/*
 * Differential fuzzer: X2C-generated FOC controller (mbd) vs hand-coded controller (hand).
 *
 * Loads model/foc/build/libfoc_ctrl_{mbd,hand}.so side by side (RTLD_LOCAL keeps their symbols apart), drives
 * both with the same input sequences and compares every output bit after every step.
 *
 * The input contract (doc/foc/controller_interface.md section 6) excludes NaN, Inf and floats whose scaled value
 * leaves int64: the generator only produces finite floats with |x * scale| < 2^63. Everything else is fair game:
 * +-0, subnormals, FLT_MIN, values on both sides of every clamp, huge finite values, every int32 angle (with the
 * sine-table segment boundaries and +-1 around them), enable / closed_loop toggles, and currents of magnitude
 * near the 12 A trip level. Episodes (re-init + a new "personality") are long enough to wind up the PIs, trip the
 * latch and clear it again. Run: make -C test/foc_diff run [STEPS=...] [SEED=...]
 */
#include <dlfcn.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "foc_ctrl_io.h"

typedef void (*init_fn)(void);
typedef void (*step_fn)(const foc_ctrl_in_t *, foc_ctrl_out_t *);

static uint64_t rng_state;
static uint64_t rnd(void)
{ /* splitmix64 */
    uint64_t z = (rng_state += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}
static float unit(void) { return (float)(rnd() >> 40) / (float)(1u << 24); }
static float uniform(float lo, float hi) { return lo + (hi - lo) * unit(); }
static float from_bits(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static uint32_t to_bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }

/* scale factors of the four float inputs (units -> Q31): 2^31 / base */
#define I_SCALE (2147483648.0f / 20.0f)
#define V_SCALE (2147483648.0f / 32.0f)
#define W_SCALE (2147483648.0f / 600.0f)
#define INT64_LIMIT 9.2e18f

/* finite float, |x * scale| < 2^63 (a bit inside, so rounding cannot push it over) */
static int in_contract(float x, float scale)
{
    return isfinite(x) && fabsf(x) * scale < INT64_LIMIT;
}

/* an edge value for a float input with the given scale and "interesting" magnitudes (clamp levels, in units) */
static float edge_value(float scale, const float *levels, int n_levels)
{
    float x;
    switch (rnd() % 14) {
    case 0: x = 0.0f; break;
    case 1: x = -0.0f; break;
    case 2: x = from_bits((uint32_t)(rnd() & 0x807fffffu)); break;                    /* subnormal or zero */
    case 3: x = from_bits(0x00800000u | (uint32_t)(rnd() & 0x80000000u)); break;      /* +-FLT_MIN */
    case 4: x = uniform(-1e10f, 1e10f); break;                                         /* huge */
    case 5: x = (rnd() & 1u) ? 8.0e10f : -8.0e10f; break;                              /* near the int64 limit */
    case 6: x = uniform(-1e3f, 1e3f); break;
    case 7: x = from_bits((uint32_t)rnd()); break;                                     /* any bit pattern */
    case 8: x = (rnd() & 1u) ? 1e-30f : -1e-30f; break;
    default: {                                                                          /* around a clamp level */
        const float lvl = levels[rnd() % (unsigned)n_levels];
        const uint32_t b = to_bits(lvl) + (uint32_t)((int)(rnd() % 7u) - 3);          /* a few ulps either side */
        x = from_bits(b);
        if (rnd() & 1u) x = -x;
        break;
    }
    }
    return in_contract(x, scale) ? x : 0.0f;
}

static const float I_LEVELS[] = {19.0f, 12.0f, 0.0f, 1.0f, 20.0f, 40.0f, 5.0f};
static const float V_LEVELS[] = {3.2f, 31.968f, 32.0f, 24.0f, 0.0f, 12.0f};
static const float W_LEVELS[] = {540.0f, 100.0f, 0.0f, 600.0f, 250.0f};

#define N_ARR(a) ((int)(sizeof(a) / sizeof((a)[0])))

/* angle values around the sine table segment boundaries (k << 24) and the quadrant points */
static int32_t edge_angle(void)
{
    switch (rnd() % 8) {
    case 0: return INT32_MIN;
    case 1: return INT32_MAX;
    case 2: return 0;
    case 3: return (int32_t)((rnd() & 1u) ? 1 : -1);
    default: {
        const uint32_t seg = (uint32_t)(rnd() % 257u) << 24;
        const int32_t d = (int32_t)(rnd() % 5u) - 2;
        return (int32_t)(uint32_t)(seg + (uint32_t)d);
    }
    }
}

/* episode "personality" */
typedef struct {
    float w_ref;          /* current speed command [rad/s] */
    float i_amp;          /* typical current amplitude [A] */
    float vdc;            /* bus voltage [V] */
    float phase;          /* current vector phase [rad] */
    float dphase;         /* its rotation per step */
    int32_t theta;        /* encoder angle */
    int32_t dtheta;       /* its increment per step */
    unsigned enable;      /* 0/1 */
    unsigned closed_loop; /* 0/1 */
    unsigned mode;        /* 0 smooth, 1 trip-level currents, 2 random, 3 zeros (wind up) */
    unsigned p_enable_flip; /* per-mille chance per step to flip enable */
    unsigned p_cl_flip;
} scenario_t;

static void new_scenario(scenario_t *s)
{
    static const unsigned flips[] = {0u, 0u, 0u, 1u, 5u, 50u, 300u};
    s->w_ref = uniform(-700.0f, 700.0f);
    s->i_amp = (rnd() % 10u == 0u) ? uniform(0.0f, 30.0f) : uniform(0.0f, 4.0f);
    s->vdc = (rnd() % 4u == 0u) ? uniform(0.0f, 40.0f) : uniform(18.0f, 28.0f);
    s->phase = uniform(-3.2f, 3.2f);
    s->dphase = (rnd() & 1u) ? uniform(-0.3f, 0.3f) : 0.0f;
    s->theta = (int32_t)(uint32_t)rnd();
    s->dtheta = (rnd() % 3u == 0u) ? (int32_t)(uint32_t)rnd() : (int32_t)((int64_t)(rnd() % 160000000u) - 80000000);
    s->enable = (rnd() % 8u) != 0u;
    s->closed_loop = (rnd() % 3u) != 0u;
    {
        const unsigned r = (unsigned)(rnd() % 20u);   /* 50% smooth, 15% trip level, 15% random, 20% zeros */
        s->mode = (r < 10u) ? 0u : (r < 13u) ? 1u : (r < 16u) ? 2u : 3u;
    }
    s->p_enable_flip = flips[rnd() % 7u];
    s->p_cl_flip = flips[rnd() % 7u];
}

static void make_inputs(scenario_t *s, foc_ctrl_in_t *in, unsigned p_edge)
{
    float ia, ib, mag;

    /* slowly varying command and bus, occasional jumps */
    if (rnd() % 400u == 0u) s->w_ref = uniform(-700.0f, 700.0f);
    if (rnd() % 800u == 0u) s->w_ref = (rnd() & 1u) ? 0.0f : -s->w_ref;
    if (rnd() % 600u == 0u) s->vdc = uniform(0.0f, 40.0f);
    if (rnd() % 500u == 0u) s->i_amp = (rnd() % 8u == 0u) ? uniform(0.0f, 30.0f) : uniform(0.0f, 4.0f);
    if (rnd() % 700u == 0u) s->dtheta = (int32_t)((int64_t)(rnd() % 160000000u) - 80000000);
    if (rnd() % 900u == 0u) s->theta = edge_angle();
    s->phase += s->dphase;
    s->theta = (int32_t)((uint32_t)s->theta + (uint32_t)s->dtheta);
    if ((rnd() % 1000u) < s->p_enable_flip) s->enable ^= 1u;
    if ((rnd() % 1000u) < s->p_cl_flip) s->closed_loop ^= 1u;

    switch (s->mode) {
    case 0: mag = s->i_amp * (0.8f + 0.4f * unit()); break;
    case 1: mag = uniform(11.0f, 13.0f); break;                  /* around the 12 A trip level */
    case 2: mag = uniform(0.0f, 28.0f); break;
    default: mag = 0.0f; break;                                  /* zeros: let the loops wind up */
    }
    {
        const float ph = (s->mode == 2) ? uniform(-3.2f, 3.2f) : s->phase;
        ia = mag * cosf(ph);
        ib = (1.7320508f * mag * sinf(ph) - ia) * 0.5f;          /* beta = (ia + 2 ib) / sqrt(3) = mag sin(ph) */
    }
    if (s->mode == 1 && (rnd() % 2u) == 0u) {                    /* land exactly on the trip circle +- epsilon */
        const float m = 12.0f * (1.0f + (float)((int)(rnd() % 5u) - 2) * 1.0e-6f);
        ia = m * cosf(s->phase);
        ib = (1.7320508f * m * sinf(s->phase) - ia) * 0.5f;
    }

    in->ia = ia;
    in->ib = ib;
    in->vdc = s->vdc;
    in->w_ref = s->w_ref;
    in->theta_enc = s->theta;
    in->enable = (uint8_t)s->enable;
    in->closed_loop = (uint8_t)s->closed_loop;

    /* edge cases, independently per field */
    if ((rnd() % 100u) < p_edge) in->ia = edge_value(I_SCALE, I_LEVELS, N_ARR(I_LEVELS));
    if ((rnd() % 100u) < p_edge) in->ib = edge_value(I_SCALE, I_LEVELS, N_ARR(I_LEVELS));
    if ((rnd() % 100u) < p_edge) in->vdc = edge_value(V_SCALE, V_LEVELS, N_ARR(V_LEVELS));
    if ((rnd() % 100u) < p_edge) in->w_ref = edge_value(W_SCALE, W_LEVELS, N_ARR(W_LEVELS));
    if ((rnd() % 100u) < p_edge) in->theta_enc = edge_angle();
    if ((rnd() % 100u) < p_edge) in->enable = (uint8_t)((rnd() & 1u) ? rnd() : 0u);        /* any non-zero is true */
    if ((rnd() % 100u) < p_edge) in->closed_loop = (uint8_t)((rnd() & 1u) ? rnd() : 0u);

    /* the generator must obey the contract */
    if (!in_contract(in->ia, I_SCALE)) in->ia = 0.0f;
    if (!in_contract(in->ib, I_SCALE)) in->ib = 0.0f;
    if (!in_contract(in->vdc, V_SCALE)) in->vdc = 0.0f;
    if (!in_contract(in->w_ref, W_SCALE)) in->w_ref = 0.0f;
}

static void load(const char *path, init_fn *init, step_fn *step)
{
    void *h = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (h == NULL) { fprintf(stderr, "dlopen %s: %s\n", path, dlerror()); exit(2); }
    *init = (init_fn)dlsym(h, "foc_ctrl_init");
    *step = (step_fn)dlsym(h, "foc_ctrl_step");
    if (*init == NULL || *step == NULL) { fprintf(stderr, "%s: missing foc_ctrl_init/step\n", path); exit(2); }
}

static int same(const foc_ctrl_out_t *a, const foc_ctrl_out_t *b, const char **field)
{
    static const char *const names[] = {"duty_a", "duty_b", "duty_c", "id", "iq", "w_est"};
    const float fa[] = {a->duty_a, a->duty_b, a->duty_c, a->id, a->iq, a->w_est};
    const float fb[] = {b->duty_a, b->duty_b, b->duty_c, b->id, b->iq, b->w_est};
    for (int i = 0; i < 6; i++) {
        if (to_bits(fa[i]) != to_bits(fb[i])) { *field = names[i]; return 0; }
    }
    if (a->fault != b->fault) { *field = "fault"; return 0; }
    return 1;
}

int main(int argc, char **argv)
{
    const char *mbd_path = argc > 1 ? argv[1] : "../../model/foc/build/libfoc_ctrl_mbd.so";
    const char *hand_path = argc > 2 ? argv[2] : "../../model/foc/build/libfoc_ctrl_hand.so";
    const unsigned long long steps = argc > 3 ? strtoull(argv[3], NULL, 10) : 2000000ull;
    rng_state = argc > 4 ? strtoull(argv[4], NULL, 10) : 1ull;

    init_fn mbd_init, hand_init;
    step_fn mbd_step, hand_step;
    load(mbd_path, &mbd_init, &mbd_step);
    load(hand_path, &hand_init, &hand_step);

    scenario_t sc;
    foc_ctrl_in_t in;
    unsigned p_edge = 0;
    unsigned long long since_init = 0, episodes = 0;
    unsigned long long n_fault_steps = 0, n_trips = 0, n_clears = 0, n_active = 0, n_duty_sat = 0, n_open_loop = 0;
    unsigned prev_fault = 0;

    memset(&sc, 0, sizeof sc);
    memset(&in, 0, sizeof in);
    for (unsigned long long k = 0; k < steps; k++) {
        if (k == 0 || (rnd() % 4000u) == 0u) {              /* new episode: re-init, new personality, edge rate */
            static const unsigned rates[] = {0u, 0u, 0u, 1u, 3u, 10u, 30u, 100u};
            mbd_init();
            hand_init();
            new_scenario(&sc);
            since_init = 0;
            prev_fault = 0;
            episodes++;
            p_edge = rates[rnd() % 8u];
        }
        make_inputs(&sc, &in, p_edge);

        foc_ctrl_out_t a, b;
        memset(&a, 0xA5, sizeof a);
        memset(&b, 0x5A, sizeof b);
        mbd_step(&in, &a);
        hand_step(&in, &b);

        const char *field = NULL;
        if (!same(&a, &b, &field)) {
            printf("MISMATCH step %llu (episode %llu, %llu steps after init, edge %u%%): %s\n", k, episodes,
                   since_init, p_edge, field);
            printf("  out mbd : %a %a %a %a %a %a fault=%u\n", (double)a.duty_a, (double)a.duty_b, (double)a.duty_c,
                   (double)a.id, (double)a.iq, (double)a.w_est, (unsigned)a.fault);
            printf("  out hand: %a %a %a %a %a %a fault=%u\n", (double)b.duty_a, (double)b.duty_b, (double)b.duty_c,
                   (double)b.id, (double)b.iq, (double)b.w_est, (unsigned)b.fault);
            printf("  in: ia=%a ib=%a vdc=%a w_ref=%a theta_enc=%d enable=%u closed_loop=%u\n", (double)in.ia,
                   (double)in.ib, (double)in.vdc, (double)in.w_ref, (int)in.theta_enc, (unsigned)in.enable,
                   (unsigned)in.closed_loop);
            return 1;
        }
        if (a.fault) { n_fault_steps++; if (!prev_fault) n_trips++; }
        else if (prev_fault) n_clears++;
        prev_fault = a.fault;
        if (in.enable && !a.fault) n_active++;
        if (a.duty_a == 0.0f || a.duty_b == 0.0f || a.duty_c == 0.0f || a.duty_a > 0.99999f ||
            a.duty_b > 0.99999f || a.duty_c > 0.99999f)
            n_duty_sat++;
        if (!in.closed_loop) n_open_loop++;
        since_init++;
    }
    printf("PASS: %llu steps, %llu episodes, no mismatch\n", steps, episodes);
    printf("coverage: %llu active steps, %llu steps with fault set (%llu trips, %llu clears), %llu steps with a saturated "
           "duty, %llu open-loop steps\n", n_active, n_fault_steps, n_trips, n_clears, n_duty_sat, n_open_loop);
    return 0;
}
