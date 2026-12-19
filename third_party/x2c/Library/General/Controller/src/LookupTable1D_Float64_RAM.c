/*
 * Copyright (c) 2013, Linz Center of Mechatronics GmbH (LCM), web: www.lcm.at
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
 * $LastChangedRevision: 4227 $
 * $LastChangedDate:: 2026-05-07 12:38:12 +0200#$
 */
/* USERCODE-BEGIN:Description                                                                                         */
/* Description: */
/* USERCODE-END:Description                                                                                           */
#include <stddef.h>
#include "LookupTable1D_Float64_RAM.h"

/* all used update functions to ram for c2000                                                                         */
#if defined(__ALL_UPDATE_FUNC_2_RAM_C2000__)
    #pragma CODE_SECTION(LookupTable1D_Float64_RAM_Update, "ramfuncs")
#endif

/* USERCODE-BEGIN:PreProcessor                                                                                        */
/* Inputs */
#define IN_X        (*block->x)

/* Outputs */
#define OUT         (block->Out)

/* Parameters */
#if !defined(X2C_USE_UNION_FOR_POINTER)
#define TABLE_DATA   (block->Table)
#else
#define TABLE_DATA   (block->Table.ptr)
#endif

#define DIM_X        (block->dimX)
#define GAIN_X       (block->gainX)
#define OFFSET_X     (block->offsetX)

/* USERCODE-END:PreProcessor                                                                                          */

/**********************************************************************************************************************/
/** Update                                                                                                           **/
/**********************************************************************************************************************/
void LookupTable1D_Float64_RAM_Update(LOOKUPTABLE1D_FLOAT64_RAM *block)
{
/* USERCODE-BEGIN:UpdateFnc                                                                                           */
    float64 tmp;
    uint16 idxx;
    float64 fact, factx, deltax;
    float64 inx;

    /** - scale input */
    inx = (IN_X - OFFSET_X) * GAIN_X;

    /** - check boundaries */
    if (inx < 0.0)
    {
        /* input below lower boundary -> cutoff */
        tmp = TABLE_DATA[0];       /* f(0) */
    }
    else if ((uint16)inx >= DIM_X) /* uint16 cast is needed to get floor value of input */
    {
        /* input above higher boundary -> cutoff */
        tmp = TABLE_DATA[DIM_X];   /* f(end) */
    }
    else
    {
        /* input within boundaries -> interpolation */
        /** - calculate table index */
        idxx = (uint16)inx;            /*  x */

        /** - calculate fractual part */
        deltax = inx - (float64)idxx;            /* dx */

        /** - calculate value at lattice points */
        fact  = TABLE_DATA[idxx];       /* f(x) */
        factx = TABLE_DATA[idxx + 1u];   /* f(x+1) */

        /** - linear interpolation */
        tmp = (factx - fact) * deltax;  /* dx*(f(x+1) - f(x)) */
        tmp = fact + tmp;               /* f(x) + dx*(f(x+1) - f(x)) */
    }

    OUT = tmp;

/* USERCODE-END:UpdateFnc                                                                                             */

}

/**********************************************************************************************************************/
/** Initialization                                                                                                   **/
/**********************************************************************************************************************/
void LookupTable1D_Float64_RAM_Init(LOOKUPTABLE1D_FLOAT64_RAM *block)
{
    block->identifier = LOOKUPTABLE1D_FLOAT64_RAM_ID;
    block->Out = 0.0;
/* USERCODE-BEGIN:InitFnc                                                                                             */
/* USERCODE-END:InitFnc                                                                                               */
}

/**********************************************************************************************************************/
/** Load block data                                                                                                  **/
/**********************************************************************************************************************/
uint8 LookupTable1D_Float64_RAM_Load(const LOOKUPTABLE1D_FLOAT64_RAM *block, uint8 data[], uint16 *dataLength, uint16 maxSize)
{
    uint8 error = 0u;
    if (maxSize < 2074u)
    {
        error = 1u;
    }
    else
    {
        uint16 i;
        uint64 tmp64;
        for (i=0; i<257u; i++)
        {
            (void) memcpy((void*)&tmp64, (const void*)&block->Table[i], sizeof(uint64));
            data[(8u*i)] = (uint8)(tmp64 & 0xFFu);
            data[(8u*i) + 1u] = (uint8)((tmp64 >> 8) & 0xFFu);
            data[(8u*i) + 2u] = (uint8)((tmp64 >> 16) & 0xFFu);
            data[(8u*i) + 3u] = (uint8)((tmp64 >> 24) & 0xFFu);
            data[(8u*i) + 4u] = (uint8)((tmp64 >> 32) & 0xFFu);
            data[(8u*i) + 5u] = (uint8)((tmp64 >> 40) & 0xFFu);
            data[(8u*i) + 6u] = (uint8)((tmp64 >> 48) & 0xFFu);
            data[(8u*i) + 7u] = (uint8)((tmp64 >> 56) & 0xFFu);
        }
        data[2056] = (uint8)(block->dimX & 0xFFu);
        data[2057] = (uint8)((block->dimX >> 8) & 0xFFu);
        (void) memcpy((void*)&tmp64, (const void*)&block->gainX, sizeof(uint64));
        data[2058] = (uint8)(tmp64 & 0xFFu);
        data[2059] = (uint8)((tmp64 >> 8) & 0xFFu);
        data[2060] = (uint8)((tmp64 >> 16) & 0xFFu);
        data[2061] = (uint8)((tmp64 >> 24) & 0xFFu);
        data[2062] = (uint8)((tmp64 >> 32) & 0xFFu);
        data[2063] = (uint8)((tmp64 >> 40) & 0xFFu);
        data[2064] = (uint8)((tmp64 >> 48) & 0xFFu);
        data[2065] = (uint8)((tmp64 >> 56) & 0xFFu);
        (void) memcpy((void*)&tmp64, (const void*)&block->offsetX, sizeof(uint64));
        data[2066] = (uint8)(tmp64 & 0xFFu);
        data[2067] = (uint8)((tmp64 >> 8) & 0xFFu);
        data[2068] = (uint8)((tmp64 >> 16) & 0xFFu);
        data[2069] = (uint8)((tmp64 >> 24) & 0xFFu);
        data[2070] = (uint8)((tmp64 >> 32) & 0xFFu);
        data[2071] = (uint8)((tmp64 >> 40) & 0xFFu);
        data[2072] = (uint8)((tmp64 >> 48) & 0xFFu);
        data[2073] = (uint8)((tmp64 >> 56) & 0xFFu);
        *dataLength = 2074u;
/* USERCODE-BEGIN:LoadFnc                                                                                             */
/* USERCODE-END:LoadFnc                                                                                               */
    }
    return (error);
}

/**********************************************************************************************************************/
/** Save block data                                                                                                  **/
/**********************************************************************************************************************/
uint8 LookupTable1D_Float64_RAM_Save(LOOKUPTABLE1D_FLOAT64_RAM *block, const uint8 data[], uint16 dataLength)
{
    uint8 error;
    if (dataLength != 2074u)
    {
        error = 1u;
    }
    else
    {
        uint16 i;
        uint64 tmp64;
        for (i=0; i<257u; i++)
        {
            tmp64 = (uint64)((uint64)data[(8u*i)] | ((uint64)data[(8u*i) + 1u] << 8) | ((uint64)data[(8u*i) + 2u] << 16) | ((uint64)data[(8u*i) + 3u] << 24) | 
                ((uint64)data[(8u*i) + 4u] << 32) | ((uint64)data[(8u*i) + 5u] << 40) | ((uint64)data[(8u*i) + 6u] << 48) | ((uint64)data[(8u*i) + 7u] << 56));
            (void) memcpy((void*)&block->Table[i], (const void*)&tmp64, sizeof(float64));
        }
        block->dimX = (uint16)((uint16)data[2056] | ((uint16)data[2057] << 8));
        tmp64 = (uint64)((uint64)data[2058] | ((uint64)data[2059] << 8) | ((uint64)data[2060] << 16) | ((uint64)data[2061] << 24) | 
            ((uint64)data[2062] << 32) | ((uint64)data[2063] << 40) | ((uint64)data[2064] << 48) | ((uint64)data[2065] << 56));
        (void) memcpy((void*)&block->gainX, (const void*)&tmp64, sizeof(float64));
        tmp64 = (uint64)((uint64)data[2066] | ((uint64)data[2067] << 8) | ((uint64)data[2068] << 16) | ((uint64)data[2069] << 24) | 
            ((uint64)data[2070] << 32) | ((uint64)data[2071] << 40) | ((uint64)data[2072] << 48) | ((uint64)data[2073] << 56));
        (void) memcpy((void*)&block->offsetX, (const void*)&tmp64, sizeof(float64));
        error = 0u;
/* USERCODE-BEGIN:SaveFnc                                                                                             */
/* USERCODE-END:SaveFnc                                                                                               */
    }
    return (error);
}

/**********************************************************************************************************************/
/** Get block element address                                                                                        **/
/**********************************************************************************************************************/
#if !defined(LOOKUPTABLE1D_FLOAT64_RAM_ISLINKED)
void* LookupTable1D_Float64_RAM_GetAddress(LOOKUPTABLE1D_FLOAT64_RAM* block, uint16 elementId)
{
    void* addr;
    switch (elementId)
    {
        case 1:
            addr = block->x;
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
