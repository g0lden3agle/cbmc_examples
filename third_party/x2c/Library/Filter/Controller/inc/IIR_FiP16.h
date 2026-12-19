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
 * $LastChangedRevision: 4182 $
 * $LastChangedDate:: 2026-04-07 20:26:33 +0200#$
 */
/* USERCODE-BEGIN:Description                                                                                         */
/* Description: */
/* USERCODE-END:Description                                                                                           */
#ifndef IIR_FIP16_H
#define IIR_FIP16_H

#ifdef __cplusplus
extern "C" {
#endif

#include "CommonFcts.h"

#if !defined(IIR_FIP16_ISLINKED)
#define IIR_FIP16_ID ((uint16)8097)

#if !defined(X2C_USE_UNION_FOR_POINTER)
typedef struct {
    uint16          identifier;
    int16           *In;
    int16           Out;
    int16           *coeffB;
    int16           *coeffA;
    uint8           sfrB;
    uint8           sfrA;
    int16           *inputBuffer;
    int16           *outputBuffer;
    int8            indexIn;
    int8            indexOut;
    int8            orderN;
    int8            orderD;
} IIR_FIP16;
#else
typedef struct {
    uint16          identifier;
    INT16_PTR       In;
    int16           Out;
    INT16_PTR       coeffB;
    INT16_PTR       coeffA;
    uint8           sfrB;
    uint8           sfrA;
    INT16_PTR       inputBuffer;
    INT16_PTR       outputBuffer;
    int8            indexIn;
    int8            indexOut;
    int8            orderN;
    int8            orderD;
} IIR_FIP16;
#endif

#define IIR_FIP16_FUNCTIONS { \
    IIR_FIP16_ID, \
    (void (*)(void*))&IIR_FiP16_Update, \
    (void (*)(void*))&IIR_FiP16_Init, \
    (tLoadImplementationParameter)&IIR_FiP16_Load, \
    (tSaveImplementationParameter)&IIR_FiP16_Save, \
    (void* (*)(void*, uint16))&IIR_FiP16_GetAddress }

/**********************************************************************************************************************/
/** Public functions                                                                                                 **/
/**********************************************************************************************************************/
void IIR_FiP16_Update(IIR_FIP16 *block);
void IIR_FiP16_Init(IIR_FIP16 *block);
uint8 IIR_FiP16_Load(const IIR_FIP16 *block, uint8 data[], uint16 *dataLength, uint16 maxSize);
uint8 IIR_FiP16_Save(IIR_FIP16 *block, const uint8 data[], uint16 dataLength);
void* IIR_FiP16_GetAddress(IIR_FIP16 *block, uint16 elementId);

#endif

#ifdef __cplusplus
}
#endif

#endif
