/*
 * Fixed-point Q15 sine lookup table and linear interpolator.
 *
 * Table coefficients match the BSD-3-Clause X2C Sin_Table16 reference
 * (Copyright (c) 2013, Linz Center of Mechatronics GmbH) so interpolated
 * waveforms remain bit-identical across all 65,536 BAM16 phase angles.
 */
#include "q15_trig.h"

#define Q15_SIN_LUT_SIZE (257U)
#define BAM16_INDEX_SHIFT (8U)
#define BAM16_FRAC_MASK (0x00FFU)

/*
 * Portable arithmetic right-shift by 8 bits (floor division by 256).
 *
 * C99 leaves right-shifting negative signed integers implementation-defined,
 * and MISRA C:2012 Rule 10.1 forbids shifting signed operands altogether.
 * Inverting negative inputs via (-1 - value) maps [-2^31, -1] onto
 * non-negative [0, 2^31 - 1] so the shift executes purely on uint32_t
 * while reproducing two's-complement floor rounding bit-for-bit.
 */
static int32_t asr8_s32(const int32_t value)
{
    int32_t result = 0;

    if (value >= 0)
    {
        const uint32_t uval = (uint32_t)value;
        const uint32_t shifted = uval >> BAM16_INDEX_SHIFT;
        result = (int32_t)shifted;
    }
    else
    {
        const int32_t inverted = -1 - value;
        const uint32_t uval = (uint32_t)inverted;
        const uint32_t shifted = uval >> BAM16_INDEX_SHIFT;
        result = -1 - (int32_t)shifted;
    }

    return result;
}

int16_t q15_sin_bam16(const uint16_t angle_bam16)
{
    /*
     * Block-scoped per MISRA C:2012 Rule 8.9: 256 equal intervals across
     * [0, +pi) followed by [-pi, 0), plus a 257th guard endpoint (0) so
     * index 255 interpolates cleanly to index 256 without a wrap branch.
     */
    static const int16_t k_sin_lut_q15[Q15_SIN_LUT_SIZE] = {
        0,      804,    1608,   2410,   3212,   4011,   4808,   5602,   6393,   7179,   7962,   8739,   9512,   10278,
        11039,  11793,  12539,  13279,  14010,  14732,  15446,  16151,  16846,  17530,  18204,  18868,  19519,  20159,
        20787,  21403,  22005,  22594,  23170,  23731,  24279,  24811,  25329,  25832,  26319,  26790,  27245,  27683,
        28105,  28510,  28898,  29268,  29621,  29956,  30273,  30571,  30852,  31113,  31356,  31580,  31785,  31971,
        32137,  32285,  32412,  32521,  32609,  32678,  32728,  32757,  32767,  32757,  32728,  32678,  32609,  32521,
        32412,  32285,  32137,  31971,  31785,  31580,  31356,  31113,  30852,  30571,  30273,  29956,  29621,  29268,
        28898,  28510,  28105,  27683,  27245,  26790,  26319,  25832,  25329,  24811,  24279,  23731,  23170,  22594,
        22005,  21403,  20787,  20159,  19519,  18868,  18204,  17530,  16846,  16151,  15446,  14732,  14010,  13279,
        12539,  11793,  11039,  10278,  9512,   8739,   7962,   7179,   6393,   5602,   4808,   4011,   3212,   2410,
        1608,   804,    0,      -804,   -1608,  -2410,  -3212,  -4011,  -4808,  -5602,  -6393,  -7179,  -7962,  -8739,
        -9512,  -10278, -11039, -11793, -12539, -13279, -14010, -14732, -15446, -16151, -16846, -17530, -18204, -18868,
        -19519, -20159, -20787, -21403, -22005, -22594, -23170, -23731, -24279, -24811, -25329, -25832, -26319, -26790,
        -27245, -27683, -28105, -28510, -28898, -29268, -29621, -29956, -30273, -30571, -30852, -31113, -31356, -31580,
        -31785, -31971, -32137, -32285, -32412, -32521, -32609, -32678, -32728, -32757, -32767, -32757, -32728, -32678,
        -32609, -32521, -32412, -32285, -32137, -31971, -31785, -31580, -31356, -31113, -30852, -30571, -30273, -29956,
        -29621, -29268, -28898, -28510, -28105, -27683, -27245, -26790, -26319, -25832, -25329, -24811, -24279, -23731,
        -23170, -22594, -22005, -21403, -20787, -20159, -19519, -18868, -18204, -17530, -16846, -16151, -15446, -14732,
        -14010, -13279, -12539, -11793, -11039, -10278, -9512,  -8739,  -7962,  -7179,  -6393,  -5602,  -4808,  -4011,
        -3212,  -2410,  -1608,  -804,   0};

    const uint16_t idx = angle_bam16 >> BAM16_INDEX_SHIFT;
    const uint16_t frac = angle_bam16 & BAM16_FRAC_MASK;

    const int32_t y0 = (int32_t)k_sin_lut_q15[idx];
    const int32_t y1 = (int32_t)k_sin_lut_q15[idx + 1U];
    const int32_t slope = y1 - y0;
    const int32_t scaled_delta = slope * (int32_t)frac;
    const int32_t interp_step = asr8_s32(scaled_delta);
    const int32_t interpolated = y0 + interp_step;

    return (int16_t)interpolated;
}
