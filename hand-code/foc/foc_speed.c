/*
 * Start-up generator and speed estimate (ISO C99).
 */
#include "foc_speed.h"

#include "foc_tuning.h"

void foc_startup_init(foc_startup_t *s)
{
    s->ramp = 0;
    s->phase = 0U;
    s->running = false;
}

/* One slew-limited step of 'value' toward 'target', at most 'step' per sample. */
static q31_t slew(q31_t value, const q31_t *target, q31_t step)
{
    const int64_t diff = (int64_t)*target - (int64_t)value;
    q31_t out;

    if (diff > (int64_t)step)
    {
        out = (q31_t)((int64_t)value + (int64_t)step);
    }
    else if (diff < -(int64_t)step)
    {
        out = (q31_t)((int64_t)value - (int64_t)step);
    }
    else
    {
        out = *target;
    }
    return out;
}

foc_startup_out_t foc_startup_step(foc_startup_t *s, const foc_startup_cmd_t *cmd)
{
    foc_startup_out_t out;

    if (!cmd->active)
    {
        s->ramp = cmd->speed_ref;
        out.angle = 0;
    }
    else
    {
        if (!s->running)
        {
            s->ramp = cmd->speed_start;
            s->phase = q31_phase_from_angle(cmd->theta_start);
        }
        else
        {
            s->ramp = slew(s->ramp, &cmd->speed_ref, FOC_RAMP_STEP);
        }
        out.angle = q31_angle_from_phase(s->phase);
        q31_phase_add(&s->phase, q31_wide_mul(FOC_OPEN_LOOP_KI_TS, s->ramp));
    }
    s->running = cmd->active;
    out.speed_ref = s->ramp;
    return out;
}

void foc_speed_est_init(foc_speed_est_t *e)
{
    e->theta_prev = 0;
    e->primed = false;
    e->raw_prev = 0;
    e->speed = 0;
}

q31_t foc_speed_est_step(foc_speed_est_t *e, q31_t theta_enc)
{
    const q31_t step = e->primed ? q31_angle_sub(theta_enc, e->theta_prev) : 0;
    const q31_t raw = q31_scale(step, FOC_K_SPEED, FOC_K_SPEED_SHIFT);
    /* y = b0 u(k-1) - a0 y(k-1); the zero-order-hold design has no u(k) term */
    const int64_t drive = q31_shift_right(q31_wide_mul(FOC_SPEED_LPF_B0, e->raw_prev), 31U);
    const int64_t decay = q31_shift_right(q31_wide_mul(FOC_SPEED_LPF_A0, e->speed), 31U);

    e->speed = q31_sat(drive - decay);
    e->raw_prev = raw;
    e->theta_prev = theta_enc;
    e->primed = true;
    return e->speed;
}
