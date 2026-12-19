/*
 * Copyright (c) 2018, Linz Center of Mechatronics GmbH (LCM), web: www.lcm.at
 * All rights reserved.
 */
/*
 * This file is licensed according to the BSD 3-clause license as follows:
 * 
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *     * Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *     * Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *     * Neither the name of the "Linz Center of Mechatronics GmbH" and "LCM" nor
 *       the names of its contributors may be used to endorse or promote products
 *       derived from this software without specific prior written permission.
 * 
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL "Linz Center of Mechatronics GmbH" BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
/*
 * This file is part of X2C. web: x2c.lcm.at
 * $LastChangedRevision: 4201 $
 * $LastChangedDate:: 2026-04-14 13:44:45 +0200#$
 */
/* USERCODE-BEGIN:Description                                                                                         */
/* Description: Second order filter function
 * Calculation:
 *                   b0.z^2 + b1.z + b2
 *              y = -------------------- u
 *                    z^2 + a1.z + a2
 *                  -> y(k) = u(k).b0 + u(k-1).b1 + u(k-2).b2 - y(k-1).a1 - y(k-2).a2
 *
 * NOTE: The source code of this block is used in the following blocks:
 *       BandstopBiQ, BandpassBiQ, LowpassBiQ, HighpassBiQ, NotchBiQ
 */
/* USERCODE-END:Description                                                                                           */
#include <stddef.h>
#include "Biquad_FiP16.h"

/* all used update functions to ram for c2000                                                                         */
#if defined(__ALL_UPDATE_FUNC_2_RAM_C2000__)
    #pragma CODE_SECTION(Biquad_FiP16_Update, "ramfuncs")
#endif

/* USERCODE-BEGIN:PreProcessor                                                                                        */
/* Inputs */
#define IN          (*block->In)           /* Q15 */

/* Outputs */
#define OUT         (block->Out)           /* Q15 */

/* Parameter */
#define A1          (block->a1)            /* Qa1 */
#define A2          (block->a2)            /* Qa2 */
#define B0          (block->b0)            /* Qb0 */
#define B1          (block->b1)            /* Qb1 */
#define B2          (block->b2)            /* Qb2 */
#define SFRA1       (block->sfra1)         /* a1 */
#define SFRA2       (block->sfra2)         /* a2 */
#define SFRB0       (block->sfrb0)         /* b0 */
#define SFRB1       (block->sfrb1)         /* b1 */
#define SFRB2       (block->sfrb2)         /* b2 */

/* Variables */
#define IN_OLD      (block->in_old)        /* Q15 */
#define IN_VERYOLD  (block->in_veryold)    /* Q15 */
#define OUT_OLD     (block->out_old)       /* Q15 */
#define OUT_VERYOLD (block->out_veryold)   /* Q15 */

/* USERCODE-END:PreProcessor                                                                                          */

/**********************************************************************************************************************/
/** Update                                                                                                           **/
/**********************************************************************************************************************/
void Biquad_FiP16_Update(BIQUAD_FIP16 *block)
{
/* USERCODE-BEGIN:UpdateFnc                                                                                           */
    int32 temp;

    /* RULECHECKER_comment(1:0, 6:0, check_inappropriate_int, "see X2C MISRA Deviations, DEV0001", true_no_defect) */
    temp  =  ((int32)B2 * (int32)IN_VERYOLD)  >> SFRB2;     /* y(k) = b2.u(k-2) */
    temp += (((int32)B1 * (int32)IN_OLD)      >> SFRB1);    /* y(k) = b2.u(k-2) + b1.u(k-1) */
    temp += (((int32)B0 * (int32)IN)          >> SFRB0);    /* y(k) = b2.u(k-2) + b1.u(k-1) + b0.u(k) */

    temp -= (((int32)A2 * (int32)OUT_VERYOLD) >> SFRA2);    /* y(k) = b2.u(k-2) + b1.u(k-1) + b0.u(k) - a2.y(k-2) */
    temp -= (((int32)A1 * (int32)OUT_OLD)     >> SFRA1);    /* y(k) = b2.u(k-2) + b1.u(k-1) + b0.u(k) - a2.y(k-2) - a1.y(k-1) */

    /* check for overflow */
    /* Data width limitation Previous: LIMIT(temp, INT16_MAX); */
    if (temp > INT16_MAX)
    {
        temp = INT16_MAX;
    }
    else
    {
        if (temp < -INT16_MAX)
        {
            temp = -INT16_MAX;
        }
    }

    /* assign output and set values for next update call */
    OUT         = (int16)temp;
    IN_VERYOLD  = IN_OLD;
    IN_OLD      = IN;
    OUT_VERYOLD = OUT_OLD;
    OUT_OLD     = OUT;
/* USERCODE-END:UpdateFnc                                                                                             */

}

/**********************************************************************************************************************/
/** Initialization                                                                                                   **/
/**********************************************************************************************************************/
void Biquad_FiP16_Init(BIQUAD_FIP16 *block)
{
    block->identifier = BIQUAD_FIP16_ID;
    block->Out = 0;
/* USERCODE-BEGIN:InitFnc                                                                                             */
    /* reset old values */
    IN_OLD      = 0;
    IN_VERYOLD  = 0;
    OUT_OLD     = 0;
    OUT_VERYOLD = 0;
/* USERCODE-END:InitFnc                                                                                               */
}

/**********************************************************************************************************************/
/** Load block data                                                                                                  **/
/**********************************************************************************************************************/
uint8 Biquad_FiP16_Load(const BIQUAD_FIP16 *block, uint8 data[], uint16 *dataLength, uint16 maxSize)
{
    uint8 error = 0u;
    if (maxSize < 15u)
    {
        error = 1u;
    }
    else
    {
        data[0] = (uint8)((uint16)block->b0 & 0xFFu);
        data[1] = (uint8)(((uint16)block->b0 >> 8) & 0xFFu);
        data[2] = (uint8)((uint16)block->b1 & 0xFFu);
        data[3] = (uint8)(((uint16)block->b1 >> 8) & 0xFFu);
        data[4] = (uint8)((uint16)block->b2 & 0xFFu);
        data[5] = (uint8)(((uint16)block->b2 >> 8) & 0xFFu);
        data[6] = (uint8)((uint16)block->a1 & 0xFFu);
        data[7] = (uint8)(((uint16)block->a1 >> 8) & 0xFFu);
        data[8] = (uint8)((uint16)block->a2 & 0xFFu);
        data[9] = (uint8)(((uint16)block->a2 >> 8) & 0xFFu);
        data[10] = (uint8)(block->sfrb0 & 0xFFu);
        data[11] = (uint8)(block->sfrb1 & 0xFFu);
        data[12] = (uint8)(block->sfrb2 & 0xFFu);
        data[13] = (uint8)(block->sfra1 & 0xFFu);
        data[14] = (uint8)(block->sfra2 & 0xFFu);
        *dataLength = 15u;
/* USERCODE-BEGIN:LoadFnc                                                                                             */
/* USERCODE-END:LoadFnc                                                                                               */
    }
    return (error);
}

/**********************************************************************************************************************/
/** Save block data                                                                                                  **/
/**********************************************************************************************************************/
uint8 Biquad_FiP16_Save(BIQUAD_FIP16 *block, const uint8 data[], uint16 dataLength)
{
    uint8 error;
    if (dataLength != 15u)
    {
        error = 1u;
    }
    else
    {
        block->b0 = castUint16ToInt16((uint16)((uint16)data[0] | ((uint16)data[1] << 8)));
        block->b1 = castUint16ToInt16((uint16)((uint16)data[2] | ((uint16)data[3] << 8)));
        block->b2 = castUint16ToInt16((uint16)((uint16)data[4] | ((uint16)data[5] << 8)));
        block->a1 = castUint16ToInt16((uint16)((uint16)data[6] | ((uint16)data[7] << 8)));
        block->a2 = castUint16ToInt16((uint16)((uint16)data[8] | ((uint16)data[9] << 8)));
        block->sfrb0 = data[10];
        block->sfrb1 = data[11];
        block->sfrb2 = data[12];
        block->sfra1 = data[13];
        block->sfra2 = data[14];
        error = 0u;
/* USERCODE-BEGIN:SaveFnc                                                                                             */
/* USERCODE-END:SaveFnc                                                                                               */
    }
    return (error);
}

/**********************************************************************************************************************/
/** Get block element address                                                                                        **/
/**********************************************************************************************************************/
#if !defined(BIQUAD_FIP16_ISLINKED)
void* Biquad_FiP16_GetAddress(BIQUAD_FIP16* block, uint16 elementId)
{
    void* addr;
    switch (elementId)
    {
        case 1:
            addr = block->In;
            break;
        case 2:
            addr = &block->Out;
            break;
        default:
            addr = NULL;
            break;
    }
    return (addr);
}
#endif
