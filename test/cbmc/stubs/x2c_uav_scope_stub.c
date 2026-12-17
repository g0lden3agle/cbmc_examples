/*
 * Proof stub for X2C's Scope_Main (the runtime oscilloscope the generated
 * X2C_Update_1() calls last). It only records signals for the X2C GUI and
 * feeds no outport.
 */
#include "X2C.h"

void Scope_Main_Init(SCOPE_MAIN *pTScope)
{
    (void)pTScope;
}

void Scope_Main_Update(SCOPE_MAIN *pTScope)
{
    (void)pTScope;
}

uint8 Scope_Main_Load(const SCOPE_MAIN *pTScope, uint8 data[], uint16 *dataLength, uint16 maxSize)
{
    (void)pTScope;
    (void)data;
    (void)maxSize;
    if (dataLength != NULL)
    {
        *dataLength = 0u;
    }
    return 0u;
}

uint8 Scope_Main_Save(SCOPE_MAIN *pTScope, const uint8 data[], uint16 dataLength)
{
    (void)pTScope;
    (void)data;
    (void)dataLength;
    return 0u;
}

void *Scope_Main_GetAddress(SCOPE_MAIN *block, uint16 elementId)
{
    (void)block;
    (void)elementId;
    return NULL;
}
