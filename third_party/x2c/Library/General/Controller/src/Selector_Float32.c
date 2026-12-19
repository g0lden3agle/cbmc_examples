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
 * $LastChangedRevision: 4155 $
 * $LastChangedDate:: 2026-03-23 16:40:27 +0100#$
 */
/* USERCODE-BEGIN:Description                                                                                         */
/* Description:                                                               */
/*      Passing through of input signal selected by the select inport:        */
/*        Select = 0 (DSP): Out = In0                                         */
/*        Select = 1 (DSP): Out = In1                                         */
/*        ...                                                                 */
/*        Select = 7 (DSP): Out = In7                                         */
/*                                                                            */
/* USERCODE-END:Description                                                                                           */
#include <stddef.h>
#include "Selector_Float32.h"

/* all used update functions to ram for c2000                                                                         */
#if defined(__ALL_UPDATE_FUNC_2_RAM_C2000__)
    #pragma CODE_SECTION(Selector_Float32_Update, "ramfuncs")
#endif

/* USERCODE-BEGIN:PreProcessor                                                                                        */
/* Inputs */
#define SELECT          (*block->Select)

/* Outputs */
#define OUT             (block->Out)

/* USERCODE-END:PreProcessor                                                                                          */

/**********************************************************************************************************************/
/** Update                                                                                                           **/
/**********************************************************************************************************************/
void Selector_Float32_Update(SELECTOR_FLOAT32 *block)
{
/* USERCODE-BEGIN:UpdateFnc                                                                                           */
    /* RULECHECKER_comment(1:0, 4:0, check_pointer_counting , "see X2C MISRA Deviations, DEV0009", true_no_defect) */
#if defined(__TMS320C28XX_CLA__) || defined(__TMS320C28XX_CLA2__)
	OUT = **(&block->In0 + (((uint8)SELECT & 0x07u) << 1));
#else
	OUT = **(&block->In0 + ((uint8)SELECT & 0x07u));
#endif

/* USERCODE-END:UpdateFnc                                                                                             */

}

/**********************************************************************************************************************/
/** Initialization                                                                                                   **/
/**********************************************************************************************************************/
void Selector_Float32_Init(SELECTOR_FLOAT32 *block)
{
    block->identifier = SELECTOR_FLOAT32_ID;
    block->Out = 0.0f;
/* USERCODE-BEGIN:InitFnc                                                                                             */
/* USERCODE-END:InitFnc                                                                                               */
}

/**********************************************************************************************************************/
/** No Load function                                                                                                 **/
/**********************************************************************************************************************/

/**********************************************************************************************************************/
/** No Save function                                                                                                 **/
/**********************************************************************************************************************/

/**********************************************************************************************************************/
/** Get block element address                                                                                        **/
/**********************************************************************************************************************/
#if !defined(SELECTOR_FLOAT32_ISLINKED)
void* Selector_Float32_GetAddress(SELECTOR_FLOAT32* block, uint16 elementId)
{
    void* addr;
    switch (elementId)
    {
        case 1:
            addr = block->In0;
            break;
        case 2:
            addr = block->In1;
            break;
        case 3:
            addr = block->In2;
            break;
        case 4:
            addr = block->In3;
            break;
        case 5:
            addr = block->In4;
            break;
        case 6:
            addr = block->In5;
            break;
        case 7:
            addr = block->In6;
            break;
        case 8:
            addr = block->In7;
            break;
        case 9:
            addr = block->Select;
            break;
        case 10:
            addr = &block->Out;
            break;
        default:
            addr = NULL;
            break;
    }
    return (addr);
}
#endif
