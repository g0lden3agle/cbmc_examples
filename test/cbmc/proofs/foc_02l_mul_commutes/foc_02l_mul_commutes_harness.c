/*
 * F0 of the multiplication abstraction (see foc_02k_mul_uf_facts): the real 32x32 -> 64 product is commutative.
 * True by the ring laws of Z / 2^64; kept as a SAT problem because it is a minimal hard case for stock MiniSat (two
 * structurally different multipliers): expected result TIMEOUT. The abstraction itself only needs the arithmetic fact
 * (a * b and b * a are the same number), so this proof is a benchmark, not an obligation.
 */
#include <assert.h>
#include <stdint.h>

int32_t nondet_int32(void);

void harness(void)
{
    const int32_t a = nondet_int32();
    const int32_t b = nondet_int32();

    assert((int64_t)a * (int64_t)b == (int64_t)b * (int64_t)a);
}
