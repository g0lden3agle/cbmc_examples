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
#include "Biquad_Float32.h"

/* all used update functions to ram for c2000                                                                         */
#if defined(__ALL_UPDATE_FUNC_2_RAM_C2000__)
    #pragma CODE_SECTION(Biquad_Float32_Update, "ramfuncs")
#endif

/* USERCODE-BEGIN:PreProcessor                                                                                        */
/* Inputs */
#define IN          (*block->In)

/* Outputs */
#define OUT         (block->Out)

/* Parameter */
#define A1          (block->a1)
#define A2          (block->a2)
#define B0          (block->b0)
#define B1          (block->b1)
#define B2          (block->b2)

/* Variables */
#define IN_OLD      (block->in_old)
#define IN_VERYOLD  (block->in_veryold)
#define OUT_OLD     (block->out_old)
#define OUT_VERYOLD (block->out_veryold)
/* USERCODE-END:PreProcessor                                                                                          */

/**********************************************************************************************************************/
/** Update                                                                                                           **/
/**********************************************************************************************************************/
void Biquad_Float32_Update(BIQUAD_FLOAT32 *block)
{
/* USERCODE-BEGIN:UpdateFnc                                                                                           */
    float32 temp;

    temp  =  B2 * IN_VERYOLD;   /* y(k) = b2.u(k-2) */
    temp += (B1 * IN_OLD);      /* y(k) = b2.u(k-2) + b1.u(k-1) */
    temp += (B0 * IN);          /* y(k) = b2.u(k-2) + b1.u(k-1) + b0.u(k) */

    temp -= (A2 * OUT_VERYOLD); /* y(k) = b2.u(k-2) + b1.u(k-1) + b0.u(k) - a2.y(k-2) */
    temp -= (A1 * OUT_OLD);     /* y(k) = b2.u(k-2) + b1.u(k-1) + b0.u(k) - a2.y(k-2) - a1.y(k-1) */

    /* assign output and set values for next update call */
    OUT         = temp;
    IN_VERYOLD  = IN_OLD;
    IN_OLD      = IN;
    OUT_VERYOLD = OUT_OLD;
    OUT_OLD     = OUT;

/* USERCODE-END:UpdateFnc                                                                                             */

}

/**********************************************************************************************************************/
/** Initialization                                                                                                   **/
/**********************************************************************************************************************/
void Biquad_Float32_Init(BIQUAD_FLOAT32 *block)
{
    block->identifier = BIQUAD_FLOAT32_ID;
    block->Out = 0.0f;
/* USERCODE-BEGIN:InitFnc                                                                                             */
    /* reset old values */
    IN_OLD      = 0.0f;
    IN_VERYOLD  = 0.0f;
    OUT_OLD     = 0.0f;
    OUT_VERYOLD = 0.0f;
/* USERCODE-END:InitFnc                                                                                               */
}

/**********************************************************************************************************************/
/** Load block data                                                                                                  **/
/**********************************************************************************************************************/
uint8 Biquad_Float32_Load(const BIQUAD_FLOAT32 *block, uint8 data[], uint16 *dataLength, uint16 maxSize)
{
    uint8 error = 0u;
    if (maxSize < 20u)
    {
        error = 1u;
    }
    else
    {
        uint32 tmp32;
        (void) memcpy((void*)&tmp32, (const void*)&block->b0, sizeof(uint32));
        data[0] = (uint8)(tmp32 & 0xFFu);
        data[1] = (uint8)((tmp32 >> 8) & 0xFFu);
        data[2] = (uint8)((tmp32 >> 16) & 0xFFu);
        data[3] = (uint8)((tmp32 >> 24) & 0xFFu);
        (void) memcpy((void*)&tmp32, (const void*)&block->b1, sizeof(uint32));
        data[4] = (uint8)(tmp32 & 0xFFu);
        data[5] = (uint8)((tmp32 >> 8) & 0xFFu);
        data[6] = (uint8)((tmp32 >> 16) & 0xFFu);
        data[7] = (uint8)((tmp32 >> 24) & 0xFFu);
        (void) memcpy((void*)&tmp32, (const void*)&block->b2, sizeof(uint32));
        data[8] = (uint8)(tmp32 & 0xFFu);
        data[9] = (uint8)((tmp32 >> 8) & 0xFFu);
        data[10] = (uint8)((tmp32 >> 16) & 0xFFu);
        data[11] = (uint8)((tmp32 >> 24) & 0xFFu);
        (void) memcpy((void*)&tmp32, (const void*)&block->a1, sizeof(uint32));
        data[12] = (uint8)(tmp32 & 0xFFu);
        data[13] = (uint8)((tmp32 >> 8) & 0xFFu);
        data[14] = (uint8)((tmp32 >> 16) & 0xFFu);
        data[15] = (uint8)((tmp32 >> 24) & 0xFFu);
        (void) memcpy((void*)&tmp32, (const void*)&block->a2, sizeof(uint32));
        data[16] = (uint8)(tmp32 & 0xFFu);
        data[17] = (uint8)((tmp32 >> 8) & 0xFFu);
        data[18] = (uint8)((tmp32 >> 16) & 0xFFu);
        data[19] = (uint8)((tmp32 >> 24) & 0xFFu);
        *dataLength = 20u;
/* USERCODE-BEGIN:LoadFnc                                                                                             */
/* USERCODE-END:LoadFnc                                                                                               */
    }
    return (error);
}

/**********************************************************************************************************************/
/** Save block data                                                                                                  **/
/**********************************************************************************************************************/
uint8 Biquad_Float32_Save(BIQUAD_FLOAT32 *block, const uint8 data[], uint16 dataLength)
{
    uint8 error;
    if (dataLength != 20u)
    {
        error = 1u;
    }
    else
    {
        uint32 tmp32;
        tmp32 = (uint32)((uint32)data[0] | ((uint32)data[1] << 8) | ((uint32)data[2] << 16) | ((uint32)data[3] << 24));
        (void) memcpy((void*)&block->b0, (const void*)&tmp32, sizeof(float32));
        tmp32 = (uint32)((uint32)data[4] | ((uint32)data[5] << 8) | ((uint32)data[6] << 16) | ((uint32)data[7] << 24));
        (void) memcpy((void*)&block->b1, (const void*)&tmp32, sizeof(float32));
        tmp32 = (uint32)((uint32)data[8] | ((uint32)data[9] << 8) | ((uint32)data[10] << 16) | ((uint32)data[11] << 24));
        (void) memcpy((void*)&block->b2, (const void*)&tmp32, sizeof(float32));
        tmp32 = (uint32)((uint32)data[12] | ((uint32)data[13] << 8) | ((uint32)data[14] << 16) | ((uint32)data[15] << 24));
        (void) memcpy((void*)&block->a1, (const void*)&tmp32, sizeof(float32));
        tmp32 = (uint32)((uint32)data[16] | ((uint32)data[17] << 8) | ((uint32)data[18] << 16) | ((uint32)data[19] << 24));
        (void) memcpy((void*)&block->a2, (const void*)&tmp32, sizeof(float32));
        error = 0u;
/* USERCODE-BEGIN:SaveFnc                                                                                             */
/* USERCODE-END:SaveFnc                                                                                               */
    }
    return (error);
}

/**********************************************************************************************************************/
/** Get block element address                                                                                        **/
/**********************************************************************************************************************/
#if !defined(BIQUAD_FLOAT32_ISLINKED)
void* Biquad_Float32_GetAddress(BIQUAD_FLOAT32* block, uint16 elementId)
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
