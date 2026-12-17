#ifndef UAV_FP_COMPARE_H
#define UAV_FP_COMPARE_H

/*
 * Float comparison for the UAV equivalence proofs.
 *
 * Equality contract (doc/uav/controller_interface.md, sec. 6): two values
 * agree when their bits are identical, or when both are NaN. NaN payloads are
 * not part of the contract: CBMC gives every arithmetic NaN result one
 * canonical encoding, hardware propagates operand payloads.
 */

#include <math.h>
#include <stdbool.h>
#include <stdint.h>

float nondet_float(void);
_Bool nondet_bool(void);

static inline uint32_t uav_bits(float x)
{
    union {
        float f;
        uint32_t u;
    } pun;
    pun.f = x;
    return pun.u;
}

/* Bit-identical. */
static inline bool uav_bits_same(float a, float b)
{
    return uav_bits(a) == uav_bits(b);
}

/* Bit-identical, or both NaN. */
static inline bool uav_fp_same(float a, float b)
{
    return (isnan(a) && isnan(b)) || (uav_bits(a) == uav_bits(b));
}

/* Any value fp-same to x: x itself, or any NaN if x is NaN. */
static inline float uav_any_fp_same(float x)
{
    float n = nondet_float();
    __CPROVER_assume(isnan(n));
    return isnan(x) ? n : x;
}

#endif /* UAV_FP_COMPARE_H */
