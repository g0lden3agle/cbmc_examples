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
/* Description: Three dimensional look-up table with selectable number of entries and trilinear interpolation */
/* USERCODE-END:Description                                                                                           */
#include <stddef.h>
#include "LookupTable3D_FiP32.h"

/* all used update functions to ram for c2000                                                                         */
#if defined(__ALL_UPDATE_FUNC_2_RAM_C2000__)
    #pragma CODE_SECTION(LookupTable3D_FiP32_Update, "ramfuncs")
#endif

/* USERCODE-BEGIN:PreProcessor                                                                                        */
/* Inputs */
#define IN_X            (*block->x)
#define IN_Y            (*block->y)
#define IN_Z            (*block->z)

/* Outputs */
#define OUT             (block->Out)

/* Parameters */
#if !defined(X2C_USE_UNION_FOR_POINTER)
#define TABLE_DATA   (block->Table)
#else
#define TABLE_DATA   (block->Table.ptr)
#endif
#define SIZE_X          (block->sizeX)
#define SIZE_XY         (block->sizeXY)

#define SFR_X           (block->sfrX)
#define MASK_X          (block->maskX)
#define IDX_OFFSET_X    (block->idxOffsetX)
#define MIN_X           (block->minX)
#define MAX_X           (block->maxX)
#define GAIN_X          (block->gainX)
#define GAIN_X_SFR      (block->gainXsfr)
#define OFFSET_X        (block->offsetX)

#define SFR_Y           (block->sfrY)
#define MASK_Y          (block->maskY)
#define IDX_OFFSET_Y    (block->idxOffsetY)
#define MIN_Y           (block->minY)
#define MAX_Y           (block->maxY)
#define GAIN_Y          (block->gainY)
#define GAIN_Y_SFR      (block->gainYsfr)
#define OFFSET_Y        (block->offsetY)

#define SFR_Z           (block->sfrZ)
#define MASK_Z          (block->maskZ)
#define IDX_OFFSET_Z    (block->idxOffsetZ)
#define MIN_Z           (block->minZ)
#define MAX_Z           (block->maxZ)
#define GAIN_Z          (block->gainZ)
#define GAIN_Z_SFR      (block->gainZsfr)
#define OFFSET_Z        (block->offsetZ)

/* USERCODE-END:PreProcessor                                                                                          */

/**********************************************************************************************************************/
/** Update                                                                                                           **/
/**********************************************************************************************************************/
void LookupTable3D_FiP32_Update(LOOKUPTABLE3D_FIP32 *block)
{
/* USERCODE-BEGIN:UpdateFnc                                                                                           */
    int64 tmp;
    uint16 idx, idxx, idxy, idxz, idx1;
    int32 dx, dy, dz;
    int32 f000, f001, f010, f011, f100, f101, f110, f111;
    int64 c0, c1, c2, c3, c4, c5, c6, c7;
    int32 inx, iny, inz;

    /** - check input boundaries */
    if (IN_X < MIN_X)
    {
        /* input below lower boundary -> cutoff */
        inx = -INT32_MAX;
    }
    else if (IN_X > MAX_X)
    {
        /* input above higher boundary -> cutoff */
        inx = INT32_MAX;
    }
    else
    {
        /* input within boundaries -> input scaling */
        tmp = ((int64)IN_X - (int64)OFFSET_X);
        /* RULECHECKER_comment(1:0, 1:0, check_inappropriate_int, "see X2C MISRA Deviations, DEV0001", true_no_defect) */
        inx = (int32)(((int64)tmp * (int64)GAIN_X) >> GAIN_X_SFR);
    }
    if (IN_Y < MIN_Y)
    {
        /* input below lower boundary -> cutoff */
        iny = -INT32_MAX;
    }
    else if (IN_Y > MAX_Y)
    {
        /* input above higher boundary -> cutoff */
        iny = INT32_MAX;
    }
    else
    {
        /* input within boundaries -> input scaling */
        tmp = ((int64)IN_Y - (int64)OFFSET_Y);
        /* RULECHECKER_comment(1:0, 1:0, check_inappropriate_int, "see X2C MISRA Deviations, DEV0001", true_no_defect) */
        iny = (int32)(((int64)tmp * (int64)GAIN_Y) >> GAIN_Y_SFR);
    }
    if (IN_Z < MIN_Z)
    {
        /* input below lower boundary -> cutoff */
        inz = -INT32_MAX;
    }
    else if (IN_Z > MAX_Z)
    {
        /* input above higher boundary -> cutoff */
        inz = INT32_MAX;
    }
    else
    {
        /* input within boundaries -> input scaling */
        tmp = ((int64)IN_Z - (int64)OFFSET_Z);
        /* RULECHECKER_comment(1:0, 1:0, check_inappropriate_int, "see X2C MISRA Deviations, DEV0001", true_no_defect) */
        inz = (int32)(((int64)tmp * (int64)GAIN_Z) >> GAIN_Z_SFR);
    }

    /** - calculate table indexes */
    /* RULECHECKER_comment(1:0, 3:0, check_inappropriate_int, "see X2C MISRA Deviations, DEV0001", true_no_defect) */
    idxx = (uint16)((int16)((int16)(inx >> SFR_X) + (int16)IDX_OFFSET_X));    /*  x  */
    idxy = (uint16)((int16)((int16)(iny >> SFR_Y) + (int16)IDX_OFFSET_Y));    /*  y  */
    idxz = (uint16)((int16)((int16)(inz >> SFR_Z) + (int16)IDX_OFFSET_Z));    /*  z  */

    /** - calculate fractual part */
    dx = (int32)((uint32)((uint32)inx & MASK_X));                     /* dx  */
    dy = (int32)((uint32)((uint32)iny & MASK_Y));                     /* dy  */
    dz = (int32)((uint32)((uint32)inz & MASK_Z));                     /* dz  */

    /** - calculate index of lattice point zero */
    idx  = idxx + (idxy*SIZE_X) + (idxz*SIZE_XY);

    /* simplification for run-time optimization */
    idx1 = idx + 1u;

    /** - calculate value at lattice points */
    f000 = TABLE_DATA[idx];                     /* f(x  ,y  ,z  ) */
    f100 = TABLE_DATA[idx1];                    /* f(x+1,y  ,z  ) */
    f010 = TABLE_DATA[idx  + SIZE_X];           /* f(x  ,y+1,z  ) */
    f110 = TABLE_DATA[idx1 + SIZE_X];           /* f(x+1,y+1,z  ) */
    f001 = TABLE_DATA[idx  +          SIZE_XY]; /* f(x  ,y  ,z+1) */
    f101 = TABLE_DATA[idx1 +          SIZE_XY]; /* f(x+1,y  ,z+1) */
    f011 = TABLE_DATA[idx  + SIZE_X + SIZE_XY]; /* f(x  ,y+1,z+1) */
    f111 = TABLE_DATA[idx1 + SIZE_X + SIZE_XY]; /* f(x+1,y+1,z+1) */

    /** - calculate coefficients for interpolation */
    c0 = (int64)f000;
    c1 = (int64)f100 - (int64)f000;
    c2 = (int64)f010 - (int64)f000;
    c3 = (int64)f001 - (int64)f000;
    c4 = (int64)f110 - (int64)f010 - c1;                              /* c4 = f110 - f010 - f100 + f000 */
    c5 = (int64)f011 - (int64)f001 - c2;                              /* c5 = f011 - f001 - f010 + f000 */
    c6 = (int64)f101 - (int64)f001 - c1;                              /* c6 = f101 - f001 - f100 + f000 */
    c7 = (int64)f111 - (int64)f011 - (int64)f101 - (int64)f110 + (int64)f100 + (int64)f001 + c2;  /* c7 = f111 - f011 - f101 - f110 + f100 + f001 + f010 - f000 */

    /** - trilinear interpolation */
    tmp  = c0;
    /* RULECHECKER_comment(1:0, 7:0, check_inappropriate_int, "see X2C MISRA Deviations, DEV0001", true_no_defect) */
    tmp += (((int64)c1 * (int64)dx) >> SFR_X);
    tmp += (((int64)c2 * (int64)dy) >> SFR_Y);
    tmp += (((int64)c3 * (int64)dz) >> SFR_Z);
    tmp += (((((int64)c4 * (int64)dx) >> SFR_X) * (int64)dy) >> SFR_Y);
    tmp += (((((int64)c5 * (int64)dy) >> SFR_Y) * (int64)dz) >> SFR_Z);
    tmp += (((((int64)c6 * (int64)dx) >> SFR_X) * (int64)dz) >> SFR_Z);
    tmp += (((((((int64)c7 * (int64)dx) >> SFR_X) * (int64)dy) >> SFR_Y) * (int64)dz) >> SFR_Z);

    OUT = (int32)tmp;
/* USERCODE-END:UpdateFnc                                                                                             */

}

/**********************************************************************************************************************/
/** Initialization                                                                                                   **/
/**********************************************************************************************************************/
void LookupTable3D_FiP32_Init(LOOKUPTABLE3D_FIP32 *block)
{
    block->identifier = LOOKUPTABLE3D_FIP32_ID;
    block->Out = 0;
/* USERCODE-BEGIN:InitFnc                                                                                             */
/* USERCODE-END:InitFnc                                                                                               */
}

/**********************************************************************************************************************/
/** Load block data                                                                                                  **/
/**********************************************************************************************************************/
uint8 LookupTable3D_FiP32_Load(const LOOKUPTABLE3D_FIP32 *block, uint8 data[], uint16 *dataLength, uint16 maxSize)
{
    uint8 error = 0u;
    if (maxSize < 78u)
    {
        error = 1u;
    }
    else
    {
        data[0] = (uint8)(block->sfrX & 0xFFu);
        data[1] = (uint8)(block->sfrY & 0xFFu);
        data[2] = (uint8)(block->sfrZ & 0xFFu);
        data[3] = (uint8)(block->maskX & 0xFFu);
        data[4] = (uint8)((block->maskX >> 8) & 0xFFu);
        data[5] = (uint8)((block->maskX >> 16) & 0xFFu);
        data[6] = (uint8)((block->maskX >> 24) & 0xFFu);
        data[7] = (uint8)(block->maskY & 0xFFu);
        data[8] = (uint8)((block->maskY >> 8) & 0xFFu);
        data[9] = (uint8)((block->maskY >> 16) & 0xFFu);
        data[10] = (uint8)((block->maskY >> 24) & 0xFFu);
        data[11] = (uint8)(block->maskZ & 0xFFu);
        data[12] = (uint8)((block->maskZ >> 8) & 0xFFu);
        data[13] = (uint8)((block->maskZ >> 16) & 0xFFu);
        data[14] = (uint8)((block->maskZ >> 24) & 0xFFu);
        data[15] = (uint8)(block->idxOffsetX & 0xFFu);
        data[16] = (uint8)((block->idxOffsetX >> 8) & 0xFFu);
        data[17] = (uint8)(block->idxOffsetY & 0xFFu);
        data[18] = (uint8)((block->idxOffsetY >> 8) & 0xFFu);
        data[19] = (uint8)(block->idxOffsetZ & 0xFFu);
        data[20] = (uint8)((block->idxOffsetZ >> 8) & 0xFFu);
        data[21] = (uint8)(block->sizeX & 0xFFu);
        data[22] = (uint8)((block->sizeX >> 8) & 0xFFu);
        data[23] = (uint8)(block->sizeY & 0xFFu);
        data[24] = (uint8)((block->sizeY >> 8) & 0xFFu);
        data[25] = (uint8)(block->sizeXY & 0xFFu);
        data[26] = (uint8)((block->sizeXY >> 8) & 0xFFu);
        data[27] = (uint8)((uint32)block->gainX & 0xFFu);
        data[28] = (uint8)(((uint32)block->gainX >> 8) & 0xFFu);
        data[29] = (uint8)(((uint32)block->gainX >> 16) & 0xFFu);
        data[30] = (uint8)(((uint32)block->gainX >> 24) & 0xFFu);
        data[31] = (uint8)((uint32)block->gainY & 0xFFu);
        data[32] = (uint8)(((uint32)block->gainY >> 8) & 0xFFu);
        data[33] = (uint8)(((uint32)block->gainY >> 16) & 0xFFu);
        data[34] = (uint8)(((uint32)block->gainY >> 24) & 0xFFu);
        data[35] = (uint8)((uint32)block->gainZ & 0xFFu);
        data[36] = (uint8)(((uint32)block->gainZ >> 8) & 0xFFu);
        data[37] = (uint8)(((uint32)block->gainZ >> 16) & 0xFFu);
        data[38] = (uint8)(((uint32)block->gainZ >> 24) & 0xFFu);
        data[39] = (uint8)(block->gainXsfr & 0xFFu);
        data[40] = (uint8)(block->gainYsfr & 0xFFu);
        data[41] = (uint8)(block->gainZsfr & 0xFFu);
        data[42] = (uint8)((uint32)block->offsetX & 0xFFu);
        data[43] = (uint8)(((uint32)block->offsetX >> 8) & 0xFFu);
        data[44] = (uint8)(((uint32)block->offsetX >> 16) & 0xFFu);
        data[45] = (uint8)(((uint32)block->offsetX >> 24) & 0xFFu);
        data[46] = (uint8)((uint32)block->offsetY & 0xFFu);
        data[47] = (uint8)(((uint32)block->offsetY >> 8) & 0xFFu);
        data[48] = (uint8)(((uint32)block->offsetY >> 16) & 0xFFu);
        data[49] = (uint8)(((uint32)block->offsetY >> 24) & 0xFFu);
        data[50] = (uint8)((uint32)block->offsetZ & 0xFFu);
        data[51] = (uint8)(((uint32)block->offsetZ >> 8) & 0xFFu);
        data[52] = (uint8)(((uint32)block->offsetZ >> 16) & 0xFFu);
        data[53] = (uint8)(((uint32)block->offsetZ >> 24) & 0xFFu);
        data[54] = (uint8)((uint32)block->minX & 0xFFu);
        data[55] = (uint8)(((uint32)block->minX >> 8) & 0xFFu);
        data[56] = (uint8)(((uint32)block->minX >> 16) & 0xFFu);
        data[57] = (uint8)(((uint32)block->minX >> 24) & 0xFFu);
        data[58] = (uint8)((uint32)block->maxX & 0xFFu);
        data[59] = (uint8)(((uint32)block->maxX >> 8) & 0xFFu);
        data[60] = (uint8)(((uint32)block->maxX >> 16) & 0xFFu);
        data[61] = (uint8)(((uint32)block->maxX >> 24) & 0xFFu);
        data[62] = (uint8)((uint32)block->minY & 0xFFu);
        data[63] = (uint8)(((uint32)block->minY >> 8) & 0xFFu);
        data[64] = (uint8)(((uint32)block->minY >> 16) & 0xFFu);
        data[65] = (uint8)(((uint32)block->minY >> 24) & 0xFFu);
        data[66] = (uint8)((uint32)block->maxY & 0xFFu);
        data[67] = (uint8)(((uint32)block->maxY >> 8) & 0xFFu);
        data[68] = (uint8)(((uint32)block->maxY >> 16) & 0xFFu);
        data[69] = (uint8)(((uint32)block->maxY >> 24) & 0xFFu);
        data[70] = (uint8)((uint32)block->minZ & 0xFFu);
        data[71] = (uint8)(((uint32)block->minZ >> 8) & 0xFFu);
        data[72] = (uint8)(((uint32)block->minZ >> 16) & 0xFFu);
        data[73] = (uint8)(((uint32)block->minZ >> 24) & 0xFFu);
        data[74] = (uint8)((uint32)block->maxZ & 0xFFu);
        data[75] = (uint8)(((uint32)block->maxZ >> 8) & 0xFFu);
        data[76] = (uint8)(((uint32)block->maxZ >> 16) & 0xFFu);
        data[77] = (uint8)(((uint32)block->maxZ >> 24) & 0xFFu);
        *dataLength = 78u;
/* USERCODE-BEGIN:LoadFnc                                                                                             */
/* USERCODE-END:LoadFnc                                                                                               */
    }
    return (error);
}

/**********************************************************************************************************************/
/** Save block data                                                                                                  **/
/**********************************************************************************************************************/
uint8 LookupTable3D_FiP32_Save(LOOKUPTABLE3D_FIP32 *block, const uint8 data[], uint16 dataLength)
{
    uint8 error;
    if (dataLength != 78u)
    {
        error = 1u;
    }
    else
    {
        block->sfrX = data[0];
        block->sfrY = data[1];
        block->sfrZ = data[2];
        block->maskX = (uint32)((uint32)data[3] | ((uint32)data[4] << 8) | ((uint32)data[5] << 16) | ((uint32)data[6] << 24));
        block->maskY = (uint32)((uint32)data[7] | ((uint32)data[8] << 8) | ((uint32)data[9] << 16) | ((uint32)data[10] << 24));
        block->maskZ = (uint32)((uint32)data[11] | ((uint32)data[12] << 8) | ((uint32)data[13] << 16) | ((uint32)data[14] << 24));
        block->idxOffsetX = (uint16)((uint16)data[15] | ((uint16)data[16] << 8));
        block->idxOffsetY = (uint16)((uint16)data[17] | ((uint16)data[18] << 8));
        block->idxOffsetZ = (uint16)((uint16)data[19] | ((uint16)data[20] << 8));
        block->sizeX = (uint16)((uint16)data[21] | ((uint16)data[22] << 8));
        block->sizeY = (uint16)((uint16)data[23] | ((uint16)data[24] << 8));
        block->sizeXY = (uint16)((uint16)data[25] | ((uint16)data[26] << 8));
        block->gainX = castUint32ToInt32((uint32)((uint32)data[27] | ((uint32)data[28] << 8) | ((uint32)data[29] << 16) | ((uint32)data[30] << 24)));
        block->gainY = castUint32ToInt32((uint32)((uint32)data[31] | ((uint32)data[32] << 8) | ((uint32)data[33] << 16) | ((uint32)data[34] << 24)));
        block->gainZ = castUint32ToInt32((uint32)((uint32)data[35] | ((uint32)data[36] << 8) | ((uint32)data[37] << 16) | ((uint32)data[38] << 24)));
        block->gainXsfr = data[39];
        block->gainYsfr = data[40];
        block->gainZsfr = data[41];
        block->offsetX = castUint32ToInt32((uint32)((uint32)data[42] | ((uint32)data[43] << 8) | ((uint32)data[44] << 16) | ((uint32)data[45] << 24)));
        block->offsetY = castUint32ToInt32((uint32)((uint32)data[46] | ((uint32)data[47] << 8) | ((uint32)data[48] << 16) | ((uint32)data[49] << 24)));
        block->offsetZ = castUint32ToInt32((uint32)((uint32)data[50] | ((uint32)data[51] << 8) | ((uint32)data[52] << 16) | ((uint32)data[53] << 24)));
        block->minX = castUint32ToInt32((uint32)((uint32)data[54] | ((uint32)data[55] << 8) | ((uint32)data[56] << 16) | ((uint32)data[57] << 24)));
        block->maxX = castUint32ToInt32((uint32)((uint32)data[58] | ((uint32)data[59] << 8) | ((uint32)data[60] << 16) | ((uint32)data[61] << 24)));
        block->minY = castUint32ToInt32((uint32)((uint32)data[62] | ((uint32)data[63] << 8) | ((uint32)data[64] << 16) | ((uint32)data[65] << 24)));
        block->maxY = castUint32ToInt32((uint32)((uint32)data[66] | ((uint32)data[67] << 8) | ((uint32)data[68] << 16) | ((uint32)data[69] << 24)));
        block->minZ = castUint32ToInt32((uint32)((uint32)data[70] | ((uint32)data[71] << 8) | ((uint32)data[72] << 16) | ((uint32)data[73] << 24)));
        block->maxZ = castUint32ToInt32((uint32)((uint32)data[74] | ((uint32)data[75] << 8) | ((uint32)data[76] << 16) | ((uint32)data[77] << 24)));
        error = 0u;
/* USERCODE-BEGIN:SaveFnc                                                                                             */
/* USERCODE-END:SaveFnc                                                                                               */
    }
    return (error);
}

/**********************************************************************************************************************/
/** Get block element address                                                                                        **/
/**********************************************************************************************************************/
#if !defined(LOOKUPTABLE3D_FIP32_ISLINKED)
void* LookupTable3D_FiP32_GetAddress(LOOKUPTABLE3D_FIP32* block, uint16 elementId)
{
    void* addr;
    switch (elementId)
    {
        case 1:
            addr = block->x;
            break;
        case 2:
            addr = block->y;
            break;
        case 3:
            addr = block->z;
            break;
        case 4:
            addr = &block->Out;
            break;
        default:
            addr = NULL;
            break;
    }
    return (addr);
}
#endif
