/*
 * Single-precision helpers shared by the autopilot modules (ISO C99).
 */
#include "uav_math.h"

#include <float.h>
#include <math.h>
#include <stdbool.h>

#include "uav_tuning.h"

float uav_clamp(float x, uav_limits_t lim)
{
    float y = x;

    if (y > lim.hi)
    {
        y = lim.hi;
    }
    else if (y < lim.lo)
    {
        y = lim.lo;
    }
    else
    {
        /* inside the limits (or NaN): unchanged */
    }

    return y;
}

float uav_wrap_angle(float angle)
{
    float wrapped = angle;

    if (wrapped >= UAV_PI)
    {
        wrapped = fmodf(wrapped, UAV_TWO_PI);
        if (wrapped >= UAV_PI)
        {
            wrapped = wrapped - UAV_TWO_PI;
        }
    }
    else if (wrapped < -UAV_PI)
    {
        wrapped = fmodf(wrapped, UAV_TWO_PI);
        if (wrapped < -UAV_PI)
        {
            wrapped = wrapped + UAV_TWO_PI;
        }
    }
    else
    {
        /* already in [-pi, pi) */
    }

    return wrapped;
}

float uav_safe_div(float lhs, float rhs)
{
    float quotient;

    if (fpclassify(rhs) == FP_ZERO)
    {
        if (lhs > 0.0f)
        {
            quotient = FLT_MAX;
        }
        else if (lhs < 0.0f)
        {
            quotient = -FLT_MAX;
        }
        else
        {
            quotient = 0.0f;
        }
    }
    else
    {
        quotient = lhs / rhs;
    }

    return quotient;
}

float uav_abs(float x)
{
    float magnitude = x;

    if (x < 0.0f)
    {
        magnitude = -x;
    }

    return magnitude;
}

float uav_sqrt_abs(float x)
{
    return sqrtf(uav_abs(x));
}

float uav_atan(float x)
{
    return atan2f(x, 1.0f);
}

bool uav_latch_select(bool *latched, float command, float threshold)
{
    /* a NaN command carries no decision: keep the previous selection */
    if (isnan(command) == 0)
    {
        *latched = (command >= threshold);
    }

    return *latched;
}
