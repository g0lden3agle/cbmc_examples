/*
 * Q31 fixed-point helpers (ISO C99).
 *
 * A q31_t is an int32_t read as value / 2^31, so 1.0 is just out of range. The saturating helpers keep results in
 * [-INT32_MAX, INT32_MAX] (never INT32_MIN), which keeps negation and absolute value total.
 *
 * The one platform assumption is that right shifts of negative values are arithmetic (they round toward minus
 * infinity): implementation-defined in C99 but what GCC, Clang and CBMC do, and the controller's rounding depends
 * on it. It lives in q31_shift_right() only. Phase and angle arithmetic wraps in unsigned types and is converted
 * back to signed without relying on implementation-defined conversions; nothing here overflows a signed type.
 */
#ifndef Q31_H
#define Q31_H

#include <stdint.h>

typedef int32_t q31_t;

/* Closed interval [lo, hi] used for saturations. */
typedef struct
{
    q31_t lo;
    q31_t hi;
} q31_range_t;

/* Conversion of a float input to Q31: x * scale, then clamped to 'range'. */
typedef struct
{
    float scale;
    q31_range_t range;
} q31_input_t;

#define Q31_MAX INT32_MAX
#define Q31_MIN_SAT (-INT32_MAX)

/* Number of table segments' worth of entries in a sine / square-root table. */
#define Q31_TABLE_SIZE 257

/* floor(x / 2^n) for 0 <= n < 63 (arithmetic shift). */
int64_t q31_shift_right(int64_t x, uint32_t n);

/* x clamped to [-INT32_MAX, INT32_MAX]. */
q31_t q31_sat(int64_t x);

/* x clamped to the range; returns hi when x > hi, else lo when x < lo, else x. */
q31_t q31_clamp(int64_t x, q31_range_t range);

q31_t q31_add(q31_t a, q31_t b);
q31_t q31_sub(q31_t a, q31_t b);
q31_t q31_neg(q31_t a);

/* |a|, with |INT32_MIN| = INT32_MAX. */
q31_t q31_abs(q31_t a);

/*
 * a * b rounded toward minus infinity (product >> 31). INT32_MIN is treated as -INT32_MAX first, so the
 * product never reaches +1.0.
 */
q31_t q31_mul(q31_t a, q31_t b);

/*
 * a * g / 2^shift, rounded toward minus infinity and saturated: multiplication by a constant whose
 * mantissa g carries 'shift' fractional bits.
 */
q31_t q31_scale(q31_t a, q31_t g, uint32_t shift);

/* floor(-a / 2), the gain -0.5, as a shift. */
q31_t q31_neg_half(q31_t a);

/*
 * num / den as a Q31 fraction, truncated toward zero. Saturates to +-INT32_MAX when |num| >= |den| (the
 * sign is positive when the signs agree, with den = 0 counting as positive), and 0 / 0 is 0.
 */
q31_t q31_div(q31_t num, q31_t den);

/* sin(pi * angle) and cos(pi * angle) for angle in Q31 turns of pi (INT32_MIN..INT32_MAX = [-pi, pi)). */
q31_t q31_sin(q31_t angle);
q31_t q31_cos(q31_t angle);

/* sqrt(a^2 + b^2), table interpolated, saturating at 1.0. */
q31_t q31_hypot(q31_t a, q31_t b);

/* a - b modulo 2^32: the signed difference between two angles. */
q31_t q31_angle_sub(q31_t a, q31_t b);

/* Low 32 bits of bits [62:31] of a Q62 phase accumulator, read as a signed angle. */
q31_t q31_angle_from_phase(uint64_t phase);

/* a Q31 angle widened into a Q62 phase accumulator. */
uint64_t q31_phase_from_angle(q31_t angle);

/* Exact product a * b (Q62). */
int64_t q31_wide_mul(q31_t a, q31_t b);

/* *phase += term modulo 2^64. */
void q31_phase_add(uint64_t *phase, int64_t term);

/* *acc += term modulo 2^64, read back as signed (integrator accumulator, Q62). */
void q31_acc_add(int64_t *acc, int64_t term);

/*
 * (int64_t)(x * scale) clamped to the input's range. x must be finite with |x * scale| < 2^63 (the conversion to
 * an integer is undefined otherwise).
 */
q31_t q31_from_float(float x, const q31_input_t *input);

/* (float)a * scale. */
float q31_to_float(q31_t a, float scale);

#endif /* Q31_H */
