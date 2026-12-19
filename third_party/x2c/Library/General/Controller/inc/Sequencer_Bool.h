/*
 * Copyright (c) 2014, Linz Center of Mechatronics GmbH (LCM), web: www.lcm.at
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
/* Description: Generation of time delayed (enable) sequence. */
/* USERCODE-END:Description                                                                                           */
#ifndef SEQUENCER_BOOL_H
#define SEQUENCER_BOOL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "CommonFcts.h"

#if !defined(SEQUENCER_BOOL_ISLINKED)
#define SEQUENCER_BOOL_ID ((uint16)463)

#if !defined(X2C_USE_UNION_FOR_POINTER)
typedef struct {
    uint16          identifier;
    bool            *Start;
    bool            Out1;
    bool            Out2;
    bool            Out3;
    bool            Out4;
    uint16          delay1;
    uint16          delay2;
    uint16          delay3;
    uint16          delay4;
    uint16          cnt;
    bool            start_old;
} SEQUENCER_BOOL;
#else
typedef struct {
    uint16          identifier;
    BOOL_PTR        Start;
    bool            Out1;
    bool            Out2;
    bool            Out3;
    bool            Out4;
    uint16          delay1;
    uint16          delay2;
    uint16          delay3;
    uint16          delay4;
    uint16          cnt;
    bool            start_old;
} SEQUENCER_BOOL;
#endif

#define SEQUENCER_BOOL_FUNCTIONS { \
    SEQUENCER_BOOL_ID, \
    (void (*)(void*))&Sequencer_Bool_Update, \
    (void (*)(void*))&Sequencer_Bool_Init, \
    (tLoadImplementationParameter)&Sequencer_Bool_Load, \
    (tSaveImplementationParameter)&Sequencer_Bool_Save, \
    (void* (*)(void*, uint16))&Sequencer_Bool_GetAddress }

/**********************************************************************************************************************/
/** Public functions                                                                                                 **/
/**********************************************************************************************************************/
void Sequencer_Bool_Update(SEQUENCER_BOOL *block);
void Sequencer_Bool_Init(SEQUENCER_BOOL *block);
uint8 Sequencer_Bool_Load(const SEQUENCER_BOOL *block, uint8 data[], uint16 *dataLength, uint16 maxSize);
uint8 Sequencer_Bool_Save(SEQUENCER_BOOL *block, const uint8 data[], uint16 dataLength);
void* Sequencer_Bool_GetAddress(SEQUENCER_BOOL *block, uint16 elementId);

#endif

#ifdef __cplusplus
}
#endif

#endif
