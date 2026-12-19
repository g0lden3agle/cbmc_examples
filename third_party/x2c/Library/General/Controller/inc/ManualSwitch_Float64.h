/*
 * Copyright (c) 2017, Linz Center of Mechatronics GmbH (LCM), web: www.lcm.at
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
/**     Description:    Toggling between the 2 inputs                        **/
/**                                                                          **/
/* USERCODE-END:Description                                                                                           */
#ifndef MANUALSWITCH_FLOAT64_H
#define MANUALSWITCH_FLOAT64_H

#ifdef __cplusplus
extern "C" {
#endif

#include "CommonFcts.h"

#if !defined(MANUALSWITCH_FLOAT64_ISLINKED)
#define MANUALSWITCH_FLOAT64_ID ((uint16)148)

#if !defined(X2C_USE_UNION_FOR_POINTER)
typedef struct {
    uint16          identifier;
    float64         *In1;
    float64         *In2;
    float64         Out;
    uint8           Toggle;
    float64         *SelectedIn;
} MANUALSWITCH_FLOAT64;
#else
typedef struct {
    uint16          identifier;
    FLOAT64_PTR     In1;
    FLOAT64_PTR     In2;
    float64         Out;
    uint8           Toggle;
    FLOAT64_PTR     SelectedIn;
} MANUALSWITCH_FLOAT64;
#endif

#define MANUALSWITCH_FLOAT64_FUNCTIONS { \
    MANUALSWITCH_FLOAT64_ID, \
    (void (*)(void*))&ManualSwitch_Float64_Update, \
    (void (*)(void*))&ManualSwitch_Float64_Init, \
    (tLoadImplementationParameter)&ManualSwitch_Float64_Load, \
    (tSaveImplementationParameter)&ManualSwitch_Float64_Save, \
    (void* (*)(void*, uint16))&ManualSwitch_Float64_GetAddress }

/**********************************************************************************************************************/
/** Public functions                                                                                                 **/
/**********************************************************************************************************************/
void ManualSwitch_Float64_Update(MANUALSWITCH_FLOAT64 *block);
void ManualSwitch_Float64_Init(MANUALSWITCH_FLOAT64 *block);
uint8 ManualSwitch_Float64_Load(const MANUALSWITCH_FLOAT64 *block, uint8 data[], uint16 *dataLength, uint16 maxSize);
uint8 ManualSwitch_Float64_Save(MANUALSWITCH_FLOAT64 *block, const uint8 data[], uint16 dataLength);
void* ManualSwitch_Float64_GetAddress(MANUALSWITCH_FLOAT64 *block, uint16 elementId);

#endif

#ifdef __cplusplus
}
#endif

#endif
