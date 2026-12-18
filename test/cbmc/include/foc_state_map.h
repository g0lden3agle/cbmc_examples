#ifndef FOC_STATE_MAP_H
#define FOC_STATE_MAP_H

/*
 * Coupling invariant between hand-code/foc (all state in foc_ctrl.c's
 * `static foc_ctrl_t s_ctrl`) and the X2C-generated model's inter-step state
 * (decoded by x2c_foc_mbd_helper.c into mbd_foc_state_t). The correspondence
 * table is in hand-code/foc/README.md.
 *
 * Included AFTER `#include "foc_ctrl.c"` so the hand code keeps internal
 * linkage in production builds.
 *
 * Every register is coupled bit-exactly. The only conditional couplings are
 * the three PI integrals: the generated PILimit keeps a stale i_old while it
 * is disabled (never read, the rising edge reloads it from Init = 0), the hand
 * code clears its integral instead. So a hand integral is coupled to a model
 * (i_old, enable_old) pair when
 *     enable_old ? i_old == integral : integral == 0.
 * The two start-up generator blocks (RateLimiter, uI) carry one enable_old
 * flag each; the hand code has one `running` flag, so both must equal it.
 */

#include <stdbool.h>

#include "x2c_foc_mbd_helper.h"

int64_t nondet_int64(void);
int32_t nondet_int32(void);
bool nondet_bool(void);

/* ---- hand-code state ------------------------------------------------------ */

/* Arbitrary hand-code state: every register any value, every flag any value. */
static inline void hand_foc_set_nondet_state(void)
{
    s_ctrl.startup.ramp = nondet_int32();
    s_ctrl.startup.phase = (uint64_t)nondet_int64();
    s_ctrl.startup.running = nondet_bool();
    s_ctrl.speed.theta_prev = nondet_int32();
    s_ctrl.speed.primed = nondet_bool();
    s_ctrl.speed.raw_prev = nondet_int32();
    s_ctrl.speed.speed = nondet_int32();
    s_ctrl.speed_pi.integral = nondet_int64();
    s_ctrl.d_pi.integral = nondet_int64();
    s_ctrl.q_pi.integral = nondet_int64();
    s_ctrl.protection.latched = nondet_bool();
}

/* One PI: the model gets enable_old = any flag that is true unless the hand integral is 0, with the same integral
 * when enabled and a free stale value when not. */
static inline void foc_couple_pi(int64_t hand_integral, int64_t *m_i, bool *m_en)
{
    const bool en = nondet_bool();
    const int64_t stale = nondet_int64();

    __CPROVER_assume(en || (hand_integral == 0));
    *m_en = en;
    *m_i = en ? hand_integral : stale;
}

/* Put the model into an arbitrary state coupled to the current hand state. */
static inline void mbd_foc_set_coupled_state(void)
{
    mbd_foc_state_t s;

    s.fault = s_ctrl.protection.latched;
    s.primed = s_ctrl.speed.primed;
    s.theta_prev = s_ctrl.speed.theta_prev;
    s.raw_prev = s_ctrl.speed.raw_prev;
    s.speed = s_ctrl.speed.speed;
    s.ramp = s_ctrl.startup.ramp;
    s.rl_enable_old = s_ctrl.startup.running;
    s.ol_enable_old = s_ctrl.startup.running;
    s.phase = (int64_t)s_ctrl.startup.phase;
    foc_couple_pi(s_ctrl.speed_pi.integral, &s.speed_i, &s.speed_en);
    foc_couple_pi(s_ctrl.d_pi.integral, &s.d_i, &s.d_en);
    foc_couple_pi(s_ctrl.q_pi.integral, &s.q_i, &s.q_en);
    mbd_foc_set_state(&s);
}

/* ---- coupling, split by subsystem (the conjunction is the full invariant) ---- */

static inline bool foc_pi_coupled(int64_t m_i, bool m_en, int64_t hand_integral)
{
    return m_en ? (m_i == hand_integral) : (hand_integral == 0);
}

static inline bool foc_protection_coupled(const mbd_foc_state_t *m)
{
    return m->fault == s_ctrl.protection.latched;
}

static inline bool foc_startup_coupled(const mbd_foc_state_t *m)
{
    return (m->rl_enable_old == s_ctrl.startup.running) && (m->ol_enable_old == s_ctrl.startup.running) &&
           (m->ramp == s_ctrl.startup.ramp) && (m->phase == (int64_t)s_ctrl.startup.phase);
}

static inline bool foc_speed_coupled(const mbd_foc_state_t *m)
{
    return (m->primed == s_ctrl.speed.primed) && (m->theta_prev == s_ctrl.speed.theta_prev) &&
           (m->raw_prev == s_ctrl.speed.raw_prev) && (m->speed == s_ctrl.speed.speed);
}

static inline bool foc_speed_pi_coupled(const mbd_foc_state_t *m)
{
    return foc_pi_coupled(m->speed_i, m->speed_en, s_ctrl.speed_pi.integral);
}

static inline bool foc_current_pi_coupled(const mbd_foc_state_t *m)
{
    return foc_pi_coupled(m->d_i, m->d_en, s_ctrl.d_pi.integral) &&
           foc_pi_coupled(m->q_i, m->q_en, s_ctrl.q_pi.integral);
}

static inline bool foc_all_coupled(const mbd_foc_state_t *m)
{
    return foc_protection_coupled(m) && foc_startup_coupled(m) && foc_speed_coupled(m) && foc_speed_pi_coupled(m) &&
           foc_current_pi_coupled(m);
}

/* Output equality: float bit patterns (never NaN: the duties and currents are finite products of integers). */
static inline bool foc_float_same(float a, float b)
{
    union
    {
        float f;
        uint32_t u;
    } x, y;

    x.f = a;
    y.f = b;
    return x.u == y.u;
}

#endif /* FOC_STATE_MAP_H */
