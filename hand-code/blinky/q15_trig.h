/**
 * @file q15_trig.h
 * @brief Fixed-point Q15 sine lookup and linear interpolation over 16-bit BAM angles.
 */
#ifndef Q15_TRIG_H
#define Q15_TRIG_H

#include <stdint.h>

/**
 * @brief Compute sin(angle) in Q15 format using a 257-point table with 8-bit linear interpolation.
 *
 * Angles use 16-bit Binary Angular Measurement (BAM16), mapping unsigned values
 * [0x0000, 0x7FFF] to [0, +pi) and [0x8000, 0xFFFF] to [-pi, 0), matching two's-complement
 * Q15 angular wrap without relying on signed integer overflow.
 *
 * @param[in] angle_bam16  16-bit binary angle across the full unit circle.
 * @return Interpolated sine value in Q15 [-32767, +32767].
 *
 * @pre  None (all 65,536 uint16_t inputs are valid).
 * @post Pure function: reads only constant lookup table data; mutates no global state
 *       and is safe to call concurrently from tasks and ISRs.
 */
int16_t q15_sin_bam16(uint16_t angle_bam16);

#endif /* Q15_TRIG_H */
