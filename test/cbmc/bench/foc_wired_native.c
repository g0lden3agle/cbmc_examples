/* Native (gcc) driver for the wired harnesses (include/foc_wired_harness.h): random in-contract inputs and random
 * coupled states against the real hand and X2C code. An independent check that the transcriptions in the harness
 * are right; it proves nothing by itself. Built and run by foc_wired_native.sh. */
#include <math.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint64_t rs = 88172645463325252ULL;
static uint64_t rnd(void)
{
    rs ^= rs << 13;
    rs ^= rs >> 7;
    rs ^= rs << 17;
    return rs;
}
static const int32_t EDGE[] = {0, 1, -1, 2, INT32_MAX, -INT32_MAX, INT32_MIN, 1288490189, 1288490188, 1288490190,
                               -1288490189, 1073741824, -1073741824, 1518500249, 0x7fff0000, 0x00010000};
int32_t nondet_int32(void)
{
    const uint64_t r = rnd();
    if ((r & 3U) == 0U)
        return EDGE[(r >> 8) % (sizeof EDGE / sizeof EDGE[0])];
    if ((r & 3U) == 1U)
        return (int32_t)((int64_t)(r >> 16) % 3000000000LL - 1500000000LL) / (1 << ((r >> 4) & 15U));
    return (int32_t)(r >> 32);
}
int64_t nondet_int64(void)
{
    const uint64_t r = rnd();
    if ((r & 7U) == 0U)
        return (int64_t)nondet_int32() * (int64_t)nondet_int32();
    if ((r & 7U) == 1U)
        return (int64_t)nondet_int32();
    return (int64_t)rnd();
}
uint32_t nondet_uint32(void) { return (uint32_t)rnd(); }
uint8_t nondet_uint8(void) { return (uint8_t)rnd(); }
_Bool nondet_bool(void) { return (rnd() >> 20) & 1U; }
float nondet_float(void)
{
    const uint64_t r = rnd();
    if ((r & 3U) == 0U)
    {
        const float e[] = {0.0f, -0.0f, 0.6f, -0.6f, 0.95f, 1.0f, -1.0f, 12.0f, 19.0f, 20.0f, 1e-30f, 1e30f, 0.1f};
        return e[(r >> 8) % (sizeof e / sizeof e[0])];
    }
    return (float)((double)(int32_t)(r >> 32) / 2147483648.0 * 30.0);
}

jmp_buf g_reject;

int main(int argc, char **argv)
{
    extern void harness(void);
    long n = (argc > 1) ? atol(argv[1]) : 1000000, used = 0;
    for (long i = 0; i < n; i++)
    {
        if (setjmp(g_reject) == 0)
        {
            harness();
            used++;
        }
    }
    printf("native wired harness: %ld trials, %ld not rejected by assumptions, no assertion failure\n", n, used);
    return 0;
}
