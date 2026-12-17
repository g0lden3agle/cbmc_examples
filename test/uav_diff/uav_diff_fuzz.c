/*
 * Differential fuzzer: X2C-generated controller (mbd) vs hand-coded controller (hand).
 *
 * Loads model/uav/build/libuav_ctrl_{mbd,hand}.so side by side (RTLD_LOCAL keeps their symbols apart),
 * drives both with the same random input sequences and compares every output after every step.
 * Equality is the proof's contract: identical bits, except that any NaN equals any NaN.
 *
 * Inputs mix realistic flight values with IEEE-754 edge cases (+-0, +-Inf, NaN payloads, subnormals,
 * FLT_MAX, huge values, mode flags around 0.5) so the NaN-hold switches, x/0 handling, angle wrapping
 * and saturations are all exercised. Run: make -C test/uav_diff run [STEPS=...] [SEED=...]
 */
#include <dlfcn.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "uav_ctrl_io.h"

typedef void (*init_fn)(void);
typedef void (*step_fn)(const uav_ctrl_in_t *, uav_ctrl_out_t *);

static const char *const OUT_NAMES[UAV_CTRL_N_OUTPUTS] = {
    "delta_e", "delta_a", "delta_r", "delta_t", "est_pn", "est_pe", "est_h", "est_Va", "est_phi", "est_theta",
    "est_chi", "est_p", "est_q", "est_r", "est_Vg", "ref_h", "ref_chi", "ref_phi", "ref_theta"};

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

static float edge_value(void)
{
    switch (rnd() % 16) {
    case 0: return 0.0f;
    case 1: return -0.0f;
    case 2: return INFINITY;
    case 3: return -INFINITY;
    case 4: return from_bits(0x7fc00000u | (uint32_t)(rnd() & 0x3fffffu));            /* qNaN, payload */
    case 5: return from_bits(0xff800000u | 1u | (uint32_t)(rnd() & 0x3fffffu));       /* -NaN (maybe sNaN) */
    case 6: return FLT_MAX;
    case 7: return -FLT_MAX;
    case 8: return from_bits((uint32_t)(rnd() & 0x807fffffu));                      /* subnormal / zero */
    case 9: return FLT_MIN;
    case 10: return uniform(-1e30f, 1e30f);
    case 11: return from_bits((uint32_t)rnd());                                       /* any bit pattern */
    case 12: return 3.14159274f;                                                     /* PI_R32 */
    case 13: return -3.14159274f;
    case 14: return 6.28318548f;
    default: return uniform(-1e6f, 1e6f);
    }
}

/* realistic value with probability (1 - p_edge), else an edge case */
static float pick(float lo, float hi, unsigned p_edge_pct)
{
    return (rnd() % 100u) < p_edge_pct ? edge_value() : uniform(lo, hi);
}

static float pick_flag(unsigned p_edge_pct)
{
    if ((rnd() % 100u) < p_edge_pct) {
        static const float specials[] = {0.5f, 0.49999997f, 0.50000006f, -0.0f, 0.0f, 1.0f};
        return (rnd() & 1u) ? edge_value() : specials[rnd() % 6u];
    }
    return (rnd() & 1u) ? 1.0f : 0.0f;
}

static void random_inputs(uav_ctrl_in_t *in, unsigned p, int gps_hold)
{
    in->gyro_x = pick(-2.0f, 2.0f, p);
    in->gyro_y = pick(-2.0f, 2.0f, p);
    in->gyro_z = pick(-2.0f, 2.0f, p);
    in->accel_x = pick(-15.0f, 15.0f, p);
    in->accel_y = pick(-15.0f, 15.0f, p);
    in->accel_z = pick(-20.0f, 5.0f, p);
    in->static_pres = pick(0.0f, 3000.0f, p);
    in->diff_pres = pick(-10.0f, 800.0f, p);
    if (!gps_hold) {
        in->gps_n = pick(-2000.0f, 2000.0f, p);
        in->gps_e = pick(-2000.0f, 2000.0f, p);
        in->gps_h = pick(0.0f, 300.0f, p);
        in->gps_Vg = pick(0.0f, 40.0f, p);
        in->gps_course = pick(-10.0f, 10.0f, p);
    }
    in->mode_est = pick_flag(p);
    in->mode_guide = pick_flag(p);
    in->mode_lon = pick_flag(p);
    in->cmd_Va = pick(15.0f, 35.0f, p);
    in->cmd_h = pick(0.0f, 300.0f, p);
    in->cmd_chi = pick(-20.0f, 20.0f, p);
    in->path_type = pick_flag(p);
    in->path_r_n = pick(-1000.0f, 1000.0f, p);
    in->path_r_e = pick(-1000.0f, 1000.0f, p);
    in->path_r_d = pick(-300.0f, 0.0f, p);
    in->path_q_n = pick(-1.0f, 1.0f, p);
    in->path_q_e = pick(-1.0f, 1.0f, p);
    in->path_q_d = pick(-0.3f, 0.3f, p);
    in->path_c_n = pick(-1000.0f, 1000.0f, p);
    in->path_c_e = pick(-1000.0f, 1000.0f, p);
    in->path_c_d = pick(-300.0f, 0.0f, p);
    in->path_rho = pick(-10.0f, 500.0f, p);
    in->path_lambda = (rnd() % 100u) < p ? edge_value() : ((rnd() & 1u) ? 1.0f : -1.0f);
    in->true_pn = pick(-2000.0f, 2000.0f, p);
    in->true_pe = pick(-2000.0f, 2000.0f, p);
    in->true_h = pick(0.0f, 300.0f, p);
    in->true_Va = pick(10.0f, 40.0f, p);
    in->true_phi = pick(-1.5f, 1.5f, p);
    in->true_theta = pick(-1.0f, 1.0f, p);
    in->true_chi = pick(-10.0f, 10.0f, p);
    in->true_p = pick(-2.0f, 2.0f, p);
    in->true_q = pick(-2.0f, 2.0f, p);
    in->true_r = pick(-2.0f, 2.0f, p);
    in->true_Vg = pick(0.0f, 40.0f, p);
}

static void *load(const char *path, init_fn *init, step_fn *step)
{
    void *h = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (h == NULL) { fprintf(stderr, "dlopen %s: %s\n", path, dlerror()); exit(2); }
    *init = (init_fn)dlsym(h, "uav_ctrl_init");
    *step = (step_fn)dlsym(h, "uav_ctrl_step");
    if (*init == NULL || *step == NULL) { fprintf(stderr, "%s: missing symbols\n", path); exit(2); }
    return h;
}

int main(int argc, char **argv)
{
    const char *mbd_path = argc > 1 ? argv[1] : "../../model/uav/build/libuav_ctrl_mbd.so";
    const char *hand_path = argc > 2 ? argv[2] : "../../model/uav/build/libuav_ctrl_hand.so";
    const unsigned long long steps = argc > 3 ? strtoull(argv[3], NULL, 10) : 2000000ull;
    rng_state = argc > 4 ? strtoull(argv[4], NULL, 10) : 1ull;

    init_fn mbd_init, hand_init;
    step_fn mbd_step, hand_step;
    load(mbd_path, &mbd_init, &mbd_step);
    load(hand_path, &hand_init, &hand_step);

    uav_ctrl_in_t in;
    memset(&in, 0, sizeof in);
    unsigned long long since_init = 0, episodes = 0, nan_outputs = 0;
    unsigned p_edge = 0;
    for (unsigned long long k = 0; k < steps; k++) {
        if (k == 0 || (rnd() % 400u) == 0u) {             /* new episode: re-init, new edge-case rate */
            mbd_init();
            hand_init();
            since_init = 0;
            episodes++;
            static const unsigned rates[] = {0u, 0u, 1u, 3u, 10u, 30u, 100u};
            p_edge = rates[rnd() % 7u];
        }
        random_inputs(&in, p_edge, since_init > 0 && (rnd() % 100u) < 97u);  /* GPS mostly held (1 Hz) */
        uav_ctrl_out_t a, b;
        memset(&a, 0xA5, sizeof a);
        memset(&b, 0x5A, sizeof b);
        mbd_step(&in, &a);
        hand_step(&in, &b);
        const float *fa = (const float *)&a, *fb = (const float *)&b;
        for (int i = 0; i < UAV_CTRL_N_OUTPUTS; i++) {
            const int both_nan = isnan(fa[i]) && isnan(fb[i]);
            if (isnan(fa[i])) nan_outputs++;
            if (!both_nan && to_bits(fa[i]) != to_bits(fb[i])) {
                printf("MISMATCH step %llu (episode %llu, %llu steps after init, edge %u%%): %s mbd=%a (0x%08x) "
                       "hand=%a (0x%08x)\n", k, episodes, since_init, p_edge, OUT_NAMES[i], (double)fa[i],
                       to_bits(fa[i]), (double)fb[i], to_bits(fb[i]));
                const float *fi = (const float *)&in;
                for (int j = 0; j < UAV_CTRL_N_INPUTS; j++) printf("  in[%d] = %a\n", j, (double)fi[j]);
                return 1;
            }
        }
        since_init++;
    }
    printf("PASS: %llu steps, %llu episodes, %llu NaN outputs compared as equal, no mismatch\n", steps, episodes,
           nan_outputs);
    return 0;
}
