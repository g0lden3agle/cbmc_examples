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
#ifndef BANDSTOPBIQ_FIP32_H
#define BANDSTOPBIQ_FIP32_H

#ifdef __cplusplus
extern "C" {
#endif

#include "CommonFcts.h"

#if !defined(BANDSTOPBIQ_FIP32_ISLINKED)
#define BANDSTOPBIQ_FIP32_ID ((uint16)8178)

#if !defined(X2C_USE_UNION_FOR_POINTER)
typedef struct {
    uint16          identifier;
    int32           *In;
    int32           Out;
    int32           b0;
    int32           b1;
    int32           b2;
    int32           a1;
    int32           a2;
    uint8           sfrb0;
    uint8           sfrb1;
    uint8           sfrb2;
    uint8           sfra1;
    uint8           sfra2;
    int32           in_old;
    int32           in_veryold;
    int32           out_old;
    int32           out_veryold;
} BANDSTOPBIQ_FIP32;
#else
typedef struct {
    uint16          identifier;
    INT32_PTR       In;
    int32           Out;
    int32           b0;
    int32           b1;
    int32           b2;
    int32           a1;
    int32           a2;
    uint8           sfrb0;
    uint8           sfrb1;
    uint8           sfrb2;
    uint8           sfra1;
    uint8           sfra2;
    int32           in_old;
    int32           in_veryold;
    int32           out_old;
    int32           out_veryold;
} BANDSTOPBIQ_FIP32;
#endif

#define BANDSTOPBIQ_FIP32_FUNCTIONS { \
    BANDSTOPBIQ_FIP32_ID, \
    (void (*)(void*))&BandstopBiQ_FiP32_Update, \
    (void (*)(void*))&BandstopBiQ_FiP32_Init, \
    (tLoadImplementationParameter)&BandstopBiQ_FiP32_Load, \
    (tSaveImplementationParameter)&BandstopBiQ_FiP32_Save, \
    (void* (*)(void*, uint16))&BandstopBiQ_FiP32_GetAddress }

/**********************************************************************************************************************/
/** Public functions                                                                                                 **/
/**********************************************************************************************************************/
void BandstopBiQ_FiP32_Update(BANDSTOPBIQ_FIP32 *block);
void BandstopBiQ_FiP32_Init(BANDSTOPBIQ_FIP32 *block);
uint8 BandstopBiQ_FiP32_Load(const BANDSTOPBIQ_FIP32 *block, uint8 data[], uint16 *dataLength, uint16 maxSize);
uint8 BandstopBiQ_FiP32_Save(BANDSTOPBIQ_FIP32 *block, const uint8 data[], uint16 dataLength);
void* BandstopBiQ_FiP32_GetAddress(BANDSTOPBIQ_FIP32 *block, uint16 elementId);

#endif

#ifdef __cplusplus
}
#endif

#endif
