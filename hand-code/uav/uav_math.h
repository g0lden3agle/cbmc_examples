/*
 * Small single-precision helpers shared by the autopilot modules.
 *
 * All helpers are total functions: they define a result for every input,
 * including zero divisors, infinities and NaN, so the control loops never
 * depend on undefined or platform-specific behaviour.
 */
#ifndef UAV_MATH_H
#define UAV_MATH_H

#include <stdbool.h>

/* Closed interval [lo, hi] used for saturations. */
typedef struct
{
    float lo;
    float hi;
} uav_limits_t;

/*
 * Clamp x into [lim.lo, lim.hi]. A NaN input is passed through unchanged
 * (it fails both comparisons), so a fault stays visible downstream.
 */
float uav_clamp(float x, uav_limits_t lim);

/*
 * Wrap an angle into [-pi, pi) using fmodf (one reduction plus at most one
 * 2 pi correction). Angles already inside the range are returned unchanged.
 */
float uav_wrap_angle(float angle);

/*
 * Division that never traps: lhs / rhs for a nonzero divisor; for a zero
 * divisor, +FLT_MAX or -FLT_MAX by the sign of lhs, and 0 for 0 / 0 or NaN / 0.
 */
float uav_safe_div(float lhs, float rhs);

/* |x| for x < 0, otherwise x itself (keeps the sign of zero and NaN payloads). */
float uav_abs(float x);

/* sqrt(|x|): the square root of the magnitude, keeping the sign of zero. */
float uav_sqrt_abs(float x);

/* atan(x), evaluated as atan2f(x, 1) so all angle math shares one libm routine. */
float uav_atan(float x);

/*
 * Update a latched binary selection from an analog command:
 *   command >= threshold -> true, command < threshold -> false,
 *   command is NaN       -> keep the previous selection.
 * threshold must not be NaN. Returns the (new) latched value.
 */
bool uav_latch_select(bool *latched, float command, float threshold);

#endif /* UAV_MATH_H */
