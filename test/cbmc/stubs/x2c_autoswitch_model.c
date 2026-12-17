/*
 * Proof model of X2C's AutoSwitch_Float32_Update, for the UAV induction-step
 * proofs, with its own equivalence proof (uav_05_autoswitch_model).
 *
 * Why: the library block keeps its hysteresis state as a pointer, Status, that
 * is set to In1 or In3 and then dereferenced (Out = *Status). In the generated
 * model both targets are fields of the one global struct x2cModel, so after
 * the update CBMC's value set only knows "somewhere inside x2cModel": the
 * dereference becomes a byte_extract at a symbolic offset over the whole
 * ~2000-field struct, for each of the 43 switches in every step. That makes
 * symbolic execution slow, and because every such read depends on every field
 * of the model, --slice-formula can no longer separate subsystems.
 *
 * The model makes the same selection and reads the output through In1 or In3
 * (constant pointers) instead of through Status. The two are equal whenever
 * Status points at In1 or In3, which X2C_Init establishes and every update
 * preserves; uav_05_autoswitch_model proves both facts.
 *
 * This file compiles the library source unchanged, with its update function
 * renamed to AutoSwitch_Float32_Update_x2c (Init, Load, Save and GetAddress
 * are the library's own), and defines the model under the original name.
 * "../src/AutoSwitch_Float32.c" is found through the include path
 * $(X2C_ROOT)/Library/General/Controller/inc (X2C_UAV_INCLUDES).
 */
#define AutoSwitch_Float32_Update AutoSwitch_Float32_Update_x2c
#include "../src/AutoSwitch_Float32.c"
#undef AutoSwitch_Float32_Update

void AutoSwitch_Float32_Update(AUTOSWITCH_FLOAT32 *block);

void AutoSwitch_Float32_Update(AUTOSWITCH_FLOAT32 *block)
{
    if (*block->Switch >= block->Thresh_up)
    {
        block->Status = block->In1;
    }
    else if (*block->Switch < block->Thresh_down)
    {
        block->Status = block->In3;
    }
    else
    {
        /* no change in hysteresis state */
    }

    block->Out = (block->Status == block->In1) ? *block->In1 : *block->In3;
}
