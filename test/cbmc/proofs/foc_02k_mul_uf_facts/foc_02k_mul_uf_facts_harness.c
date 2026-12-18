/*
 * Justification of the multiplication abstraction (test/cbmc/stubs/foc_mul_uf.c): every fact the uninterpreted
 * foc_mul64(a, b) is constrained by holds for the real product of two int32 values. For all int32 a, b:
 *
 *   F0  commutative: a * b == b * a. Not checked here: it is the ring law of Z / 2^64 and a known hard SAT problem
 *       (foc_02l_mul_commutes keeps it as a benchmark). The abstraction orders its operands, so it needs exactly this.
 *   F1  a == 0 or b == 0               -> product == 0
 *   F2  both non-zero, signs agree     -> product > 0;  signs differ -> product < 0
 *   F3  product within +-2^62; and within +-INT32_MAX^2 when both operands are in [-INT32_MAX, INT32_MAX]
 *   F4  a == -2^30 -> product == -(b * 2^30), and symmetrically for b
 *
 * Together with "same operands, same result" (a function), these are the only properties the proofs may use; the
 * model foc_mul64 is a function of the ordered operand pair that satisfies them, and the real product is one such
 * function, so every behaviour with the real multiplication is a behaviour of the model.
 */
#include <assert.h>
#include <stdint.h>

int32_t nondet_int32(void);

void harness(void)
{
    const int32_t a = nondet_int32();
    const int32_t b = nondet_int32();
    const int64_t p = (int64_t)a * (int64_t)b;
    const int64_t big = (int64_t)INT32_MAX * (int64_t)INT32_MAX;

    assert(((a != 0) && (b != 0)) || (p == 0));
    assert(((a > 0) && (b > 0)) ? (p > 0) : 1);
    assert(((a < 0) && (b < 0)) ? (p > 0) : 1);
    assert((((a > 0) && (b < 0)) || ((a < 0) && (b > 0))) ? (p < 0) : 1);
    assert((p >= -((int64_t)1 << 62)) && (p <= ((int64_t)1 << 62)));
    assert(!((a >= -INT32_MAX) && (b >= -INT32_MAX)) || ((p >= -big) && (p <= big)));
    assert((a != -((int64_t)1 << 30)) || (p == -((int64_t)b * ((int64_t)1 << 30))));
    assert((b != -((int64_t)1 << 30)) || (p == -((int64_t)a * ((int64_t)1 << 30))));
}
