/*
 * Uninterpreted-function models of `*` and `/` for the FOC equivalence proofs.
 *
 * foc_mul64(a, b) returns a fresh arbitrary value the first time a pair {a, b} is seen (commutative: the pair is
 * ordered) and the same value on every later call with the same pair. It is an over-approximation of the product:
 * every behaviour with the real product is a behaviour of the model, so a proof that holds for the model holds for the
 * real arithmetic. The result is constrained only by facts that are true of the product of two int32 values:
 *
 *   F1  a == 0 or b == 0         ->  result == 0
 *   F2  the sign rule            ->  result > 0 if the signs agree, < 0 if they differ (both non-zero)
 *   F3  |a|, |b| <= INT32_MAX    ->  |result| <= INT32_MAX^2 (< 2^62); in general |result| <= 2^62
 *   F4  a or b == -2^30          ->  result == -(other * 2^30)   (the gain -0.5 the hand code writes as a shift)
 *   F5  a == b                   ->  result >= 0                 (squares; follows from F2, kept for clarity)
 *
 * foc_div64(n, d) is a plain function of (n, d), fresh the first time; d == 0 never occurs (every caller tests it) and
 * is not constrained.
 *
 * Capacity: the tables hold FOC_UF_MUL_N / FOC_UF_DIV_N distinct calls per proof; one more call fails the assertion
 * `uf table capacity`, never silently passes.
 */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "foc_mul_uf.h"

int64_t nondet_int64(void);
float nondet_float(void);

#ifndef FOC_UF_MUL_N
#define FOC_UF_MUL_N 128U
#endif
#ifndef FOC_UF_FMUL_N
#define FOC_UF_FMUL_N 16U
#endif
#ifndef FOC_UF_DIV_N
#define FOC_UF_DIV_N 16U
#endif

static int64_t mul_lo[FOC_UF_MUL_N];
static int64_t mul_hi[FOC_UF_MUL_N];
static int64_t mul_val[FOC_UF_MUL_N];
static unsigned mul_n;

static int64_t div_n_key[FOC_UF_DIV_N];
static int64_t div_d_key[FOC_UF_DIV_N];
static int64_t div_val[FOC_UF_DIV_N];
static unsigned div_n;

static uint32_t fmul_a[FOC_UF_FMUL_N];
static uint32_t fmul_b[FOC_UF_FMUL_N];
static float fmul_val[FOC_UF_FMUL_N];
static unsigned fmul_n;

static uint32_t float_bits(float f)
{
    union
    {
        float f;
        uint32_t u;
    } x;

    x.f = f;
    return x.u;
}

int64_t foc_mul64(int64_t a, int64_t b)
{
    const int64_t lo = (a < b) ? a : b;
    const int64_t hi = (a < b) ? b : a;
    bool hit = false;
    int64_t result = 0;

#ifdef FOC_UF_LEAN
    /* Lean mode (step proofs): no assertions, so that the formula is sliced to the asserted property's cone (an
     * assertion in the stub would put every call site into every proof's cone). Always sound: the facts below are
     * only assumed when both operands are int32 values, a full table does not record the result (the same operands
     * may then differ: more behaviours, never fewer). */
    const bool int32_operands = (a == (int64_t)(int32_t)a) && (b == (int64_t)(int32_t)b);
#else
    const bool int32_operands = true;
    assert(a == (int64_t)(int32_t)a);
    assert(b == (int64_t)(int32_t)b);
#endif

    for (unsigned i = 0; i < FOC_UF_MUL_N; i++)
    {
        const bool match = (i < mul_n) && (mul_lo[i] == lo) && (mul_hi[i] == hi);

        result = (match && !hit) ? mul_val[i] : result;
        hit = hit || match;
    }

    if (!hit)
    {
        const int64_t big = (int64_t)INT32_MAX * (int64_t)INT32_MAX;
        const bool small = (lo >= -INT32_MAX) && (hi <= INT32_MAX) && (lo <= INT32_MAX) && (hi >= -INT32_MAX);
        const int64_t r = nondet_int64();
        const bool pos = ((a > 0) && (b > 0)) || ((a < 0) && (b < 0));

#ifndef FOC_UF_LEAN
        assert(mul_n < FOC_UF_MUL_N); /* uf table capacity */
#endif
        __CPROVER_assume(!int32_operands || (((a == 0) || (b == 0)) ? (r == 0) : (pos ? (r > 0) : (r < 0))));
        __CPROVER_assume((r >= -((int64_t)1 << 62)) && (r <= ((int64_t)1 << 62)) || !int32_operands);
        __CPROVER_assume(!small || ((r >= -big) && (r <= big)) || !int32_operands);
        __CPROVER_assume(!int32_operands || (a != -((int64_t)1 << 30)) || (r == -(b * ((int64_t)1 << 30))));
        __CPROVER_assume(!int32_operands || (b != -((int64_t)1 << 30)) || (r == -(a * ((int64_t)1 << 30))));
        if (mul_n < FOC_UF_MUL_N)
        {
            mul_lo[mul_n] = lo;
            mul_hi[mul_n] = hi;
            mul_val[mul_n] = r;
            mul_n++;
        }
        result = r;
    }
    return result;
}

int64_t foc_div64(int64_t n, int64_t d)
{
    bool hit = false;
    int64_t result = 0;

#ifndef FOC_UF_LEAN
    assert(d == (int64_t)(int32_t)d);
#endif

    for (unsigned i = 0; i < FOC_UF_DIV_N; i++)
    {
        const bool match = (i < div_n) && (div_n_key[i] == n) && (div_d_key[i] == d);

        result = (match && !hit) ? div_val[i] : result;
        hit = hit || match;
    }

    if (!hit)
    {
        const int64_t r = nondet_int64();

#ifndef FOC_UF_LEAN
        assert(div_n < FOC_UF_DIV_N); /* uf table capacity */
#endif
        if (div_n < FOC_UF_DIV_N)
        {
            div_n_key[div_n] = n;
            div_d_key[div_n] = d;
            div_val[div_n] = r;
            div_n++;
        }
        result = r;
    }
    return result;
}

/*
 * foc_fmul: the float multiplication of the conversions (input x * scale, Q31 * scale). Same operand bit patterns
 * give the same result; nothing else is assumed (an over-approximation of IEEE 754 multiplication). The hand code
 * and the X2C block feed the same operands, so the proofs establish equivalence of everything around the multiply.
 */
float foc_fmul(float a, float b)
{
    const uint32_t ka = float_bits(a);
    const uint32_t kb = float_bits(b);
    bool hit = false;
    float result = 0.0f;

    for (unsigned i = 0; i < FOC_UF_FMUL_N; i++)
    {
        const bool match = (i < fmul_n) && (fmul_a[i] == ka) && (fmul_b[i] == kb);

        result = (match && !hit) ? fmul_val[i] : result;
        hit = hit || match;
    }

    if (!hit)
    {
        const float r = nondet_float();

#ifndef FOC_UF_LEAN
        assert(fmul_n < FOC_UF_FMUL_N); /* uf table capacity */
#endif
        if (fmul_n < FOC_UF_FMUL_N)
        {
            fmul_a[fmul_n] = ka;
            fmul_b[fmul_n] = kb;
            fmul_val[fmul_n] = r;
            fmul_n++;
        }
        result = r;
    }
    return result;
}
