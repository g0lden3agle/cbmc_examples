/*
 * Proof stubs for unused blocks in X2C Blinky:
 *   - Scope_Main: diagnostic runtime oscilloscope (unused by outports)
 *   - Sin3Gen_FiP16: disconnected 3-phase sine block in DemoApplication
 *     (its outputs are not wired to bLED or bOsc_out)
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

void Sin3Gen_FiP16_Init(SIN3GEN_FIP16 *block)
{
    (void)block;
}

void Sin3Gen_FiP16_Update(SIN3GEN_FIP16 *block)
{
    (void)block;
}

uint8 Sin3Gen_FiP16_Load(const SIN3GEN_FIP16 *block, uint8 data[], uint16 *dataLength, uint16 maxSize)
{
    (void)block;
    (void)data;
    (void)maxSize;
    if (dataLength != NULL)
    {
        *dataLength = 0u;
    }
    return 0u;
}

uint8 Sin3Gen_FiP16_Save(SIN3GEN_FIP16 *block, const uint8 data[], uint16 dataLength)
{
    (void)block;
    (void)data;
    (void)dataLength;
    return 0u;
}

void *Sin3Gen_FiP16_GetAddress(SIN3GEN_FIP16 *block, uint16 elementId)
{
    (void)block;
    (void)elementId;
    return NULL;
}
