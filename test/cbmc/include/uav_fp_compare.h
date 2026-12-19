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

/*
 * Coupling of the values the hand code reproduces bit for bit: state
 * registers and block outputs, except the NaN-tolerant ones listed in
 * uav_state_map.h.
 *
 *   UAV_REG_SAME(a, b)  the post-state / output comparison
 *   UAV_REG_COUPLE(x)   a pre-state copy of x for the other side
 *
 * Default: bit-identical, and the copy is x itself. This is the property the
 * proofs establish, and the macros expand to exactly the code the proofs
 * always had.
 *
 * -DUAV_NAN_TOLERANT (`make UAV_NAN_TOLERANT=1`, which builds into
 * gotos-nan-tolerant/): a weaker variant for comparing solvers. Every such
 * value is compared with uav_fp_same, and every pre-state copy may be any NaN
 * where x is NaN (also for the registers that are only set up in
 * mbd_uav_set_coupled_state()). Solvers that use the SMT-LIB FloatingPoint
 * theory need it: that theory has a single NaN, so CBMC leaves the bits of a
 * NaN unconstrained when it converts a float to bits, and the bit-exact
 * comparisons fail spuriously. Not a substitute for the default proofs.
 */
#ifdef UAV_NAN_TOLERANT
#define UAV_REG_SAME(a, b) uav_fp_same((a), (b))
#define UAV_REG_COUPLE(x) uav_any_fp_same(x)
#else
#define UAV_REG_SAME(a, b) uav_bits_same((a), (b))
#define UAV_REG_COUPLE(x) (x)
#endif

#endif /* UAV_FP_COMPARE_H */
