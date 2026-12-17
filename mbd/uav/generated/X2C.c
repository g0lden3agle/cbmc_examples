/* This file is part of X2C. web: x2c.lcm.at                                                                          */

/* Model: uav_ctrl                                                                                                    */
/* Date:  2026-12-16 21:23                                                                                            */

/* X2C-Version: 6.6.4297                                                                                              */
/* X2C-Edition: Free                                                                                                  */

/* RULECHECKER_comment("X2C.c", check_function_pointer_cast, "see X2C MISRA Deviations, DEV0014", true_no_defect)     */
/* RULECHECKER_comment("X2C.c", check_local_object_scope, "see X2C MISRA Deviations, DEV0015", true_no_defect)        */

/* Common includes                                                                                                    */
#include <stddef.h>
#include "TableStruct.h"
/* Generated file includes                                                                                            */
#include "FlashTable.h"
#include "RamTable.h"
#include "X2C.h"

/**********************************************************************************************************************/
/**                                                       Model                                                      **/
/**********************************************************************************************************************/
struct X2cModel x2cModel;

/* Model identifier                                                                                                   */
const uint32 x2cModelIdentifier = 0x601D765Au;

/**********************************************************************************************************************/
/**                                                       Scope                                                      **/
/**********************************************************************************************************************/
SCOPE_MAIN x2cScope;

/* Block function table                                                                                               */
static const tBlockFunctions blockFunctionTable [24] = {
    FUNCTIONS,
    { 0u, NULL, NULL, NULL, NULL, NULL } /* End of table entry */
};

/* Parameter identifier table                                                                                         */
static const tParameterTable parameterIdTable [440] = {
    PARAMETER_TABLE,
    { 0u, NULL } /* End of table entry */
};

/* Inport Parameter identifier table                                                                                  */
static const tIoParamIdEntry inportParamIdTable [43] = {
    INPORT_PARAMID_TABLE, 
    { 0u, 0u, NULL } /* End of table entry */
};

/* Outport Parameter identifier table                                                                                 */
static const tIoParamIdEntry outportParamIdTable [20] = {
    OUTPORT_PARAMID_TABLE, 
    { 0u, 0u, NULL } /* End of table entry */
};

/* Mask Parameter identifier table                                                                                    */
static const tMaskParameterEntry maskParamIdTable [1] = {
    { 0u, NULL, NULL, NULL, NULL } /* End of table entry */
};

/* Extended Mask Parameter identifier table (used by Model API)                                                       */
const tMaskParamExtRecord maskParamExtTable [1] = {
    { 0u, 0u, NULL, NULL, NULL, NULL, NULL } /* End of table entry */
};

/* Mask Parameter data table (used by Model API)                                                                      */
const tMaskParamDataRecord maskParamDataTable [1] = {
    { 0u, 0u, NULL, 0u, 0u } /* End of table entry */
};


/**********************************************************************************************************************/
/** Model Sample Time                                                                                                **/
/**********************************************************************************************************************/
float_CoT getModelSampleTime(void)
{
    return ((float_CoT)0.01);
}

/**********************************************************************************************************************/
/**                                                  Initialization                                                  **/
/**********************************************************************************************************************/
void X2C_Init(void)
{
    /******************************************************************************************************************/
    /**                                          Initialize Block Parameters                                         **/
    /******************************************************************************************************************/

    /* Block: est/Gain1                                                                                               */
    /* Gain = 1.57704                                                                                                 */
    x2cModel.blocks.sest.bGain1.V = 1.57704f;

    /* Block: est/Va                                                                                                  */

    /* Block: est/Vg                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.bVg.Thresh_up = 0.5f;
    x2cModel.blocks.sest.bVg.Thresh_down = 0.5f;
    x2cModel.blocks.sest.bVg.Status = &RamTable_float32[0];

    /* Block: est/Vg_a                                                                                                */
    /* Gain = 0.9                                                                                                     */
    x2cModel.blocks.sest.bVg_a.V = 0.9f;

    /* Block: est/Vg_b                                                                                                */
    /* Gain = 0.1                                                                                                     */
    x2cModel.blocks.sest.bVg_b.V = 0.1f;

    /* Block: est/Vg_mix                                                                                              */

    /* Block: est/Vg_z                                                                                                */

    /* Block: est/c_1p0                                                                                               */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.sest.bc_1p0.K = 1.0f;

    /* Block: est/ekf/Gain2                                                                                           */
    /* Gain = 0.101937                                                                                                */
    x2cModel.blocks.sest.sekf.bGain2.V = 0.101937f;

    /* Block: est/ekf/Negation1                                                                                       */

    /* Block: est/ekf/Negation2                                                                                       */

    /* Block: est/ekf/P11_k                                                                                           */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sekf.bP11_k.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sekf.bP11_k.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sekf.bP11_k.Status = &RamTable_float32[1];

    /* Block: est/ekf/P11_z                                                                                           */

    /* Block: est/ekf/P12_k                                                                                           */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sekf.bP12_k.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sekf.bP12_k.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sekf.bP12_k.Status = &RamTable_float32[2];

    /* Block: est/ekf/P12_z                                                                                           */

    /* Block: est/ekf/P22_k                                                                                           */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sekf.bP22_k.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sekf.bP22_k.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sekf.bP22_k.Status = &RamTable_float32[3];

    /* Block: est/ekf/P22_z                                                                                           */

    /* Block: est/ekf/Saturation1                                                                                     */
    /* max = 1.0                                                                                                      */
    /* min = -1.0                                                                                                     */
    x2cModel.blocks.sest.sekf.bSaturation1.max = 1.0f;
    x2cModel.blocks.sest.sekf.bSaturation1.min = -1.0f;

    /* Block: est/ekf/c_0p0                                                                                           */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.sest.sekf.bc_0p0.K = 0.0f;

    /* Block: est/ekf/c_0p030461741978670857                                                                          */
    /* Value = 0.0304617                                                                                              */
    x2cModel.blocks.sest.sekf.bc_0p030461741978670857.K = 0.0304617f;

    /* Block: est/ekf/c_1p0                                                                                           */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.sest.sekf.bc_1p0.K = 1.0f;

    /* Block: est/ekf/first                                                                                           */

    /* Block: est/ekf/meas/Add17                                                                                      */

    /* Block: est/ekf/meas/Add18                                                                                      */

    /* Block: est/ekf/meas/Add19                                                                                      */

    /* Block: est/ekf/meas/Add20                                                                                      */

    /* Block: est/ekf/meas/Cos3                                                                                       */

    /* Block: est/ekf/meas/Cos4                                                                                       */

    /* Block: est/ekf/meas/Gain11                                                                                     */
    /* Gain = 9.81                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bGain11.V = 9.81f;

    /* Block: est/ekf/meas/Gain12                                                                                     */
    /* Gain = 9.81                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bGain12.V = 9.81f;

    /* Block: est/ekf/meas/Gain13                                                                                     */
    /* Gain = 9.81                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bGain13.V = 9.81f;

    /* Block: est/ekf/meas/Gain14                                                                                     */
    /* Gain = 9.81                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bGain14.V = 9.81f;

    /* Block: est/ekf/meas/Gain15                                                                                     */
    /* Gain = 9.81                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bGain15.V = 9.81f;

    /* Block: est/ekf/meas/Gain16                                                                                     */
    /* Gain = 9.81                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bGain16.V = 9.81f;

    /* Block: est/ekf/meas/Mult21                                                                                     */

    /* Block: est/ekf/meas/Mult22                                                                                     */

    /* Block: est/ekf/meas/Mult23                                                                                     */

    /* Block: est/ekf/meas/Mult24                                                                                     */

    /* Block: est/ekf/meas/Mult25                                                                                     */

    /* Block: est/ekf/meas/Mult26                                                                                     */

    /* Block: est/ekf/meas/Mult27                                                                                     */

    /* Block: est/ekf/meas/Mult28                                                                                     */

    /* Block: est/ekf/meas/Mult29                                                                                     */

    /* Block: est/ekf/meas/Mult30                                                                                     */

    /* Block: est/ekf/meas/Mult31                                                                                     */

    /* Block: est/ekf/meas/Mult32                                                                                     */

    /* Block: est/ekf/meas/Mult33                                                                                     */

    /* Block: est/ekf/meas/Mult34                                                                                     */

    /* Block: est/ekf/meas/Mult35                                                                                     */

    /* Block: est/ekf/meas/Mult36                                                                                     */

    /* Block: est/ekf/meas/Negation4                                                                                  */

    /* Block: est/ekf/meas/Negation5                                                                                  */

    /* Block: est/ekf/meas/Negation6                                                                                  */

    /* Block: est/ekf/meas/Sin3                                                                                       */

    /* Block: est/ekf/meas/Sin4                                                                                       */

    /* Block: est/ekf/meas/Sub3                                                                                       */

    /* Block: est/ekf/meas/Sub4                                                                                       */

    /* Block: est/ekf/meas/Sub5                                                                                       */

    /* Block: est/ekf/meas/Sub6                                                                                       */

    /* Block: est/ekf/meas/c_0p0                                                                                      */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bc_0p0.K = 0.0f;

    /* Block: est/ekf/meas/c_9p81                                                                                     */
    /* Value = 9.81                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bc_9p81.K = 9.81f;

    /* Block: est/ekf/meas/phi                                                                                        */

    /* Block: est/ekf/meas/theta                                                                                      */
    /* max = 1.5608                                                                                                   */
    /* min = -1.5608                                                                                                  */
    x2cModel.blocks.sest.sekf.smeas.btheta.max = 1.5608f;
    x2cModel.blocks.sest.sekf.smeas.btheta.min = -1.5608f;

    /* Block: est/ekf/meas/x/Add21                                                                                    */

    /* Block: est/ekf/meas/x/Add22                                                                                    */

    /* Block: est/ekf/meas/x/Add23                                                                                    */

    /* Block: est/ekf/meas/x/Add24                                                                                    */

    /* Block: est/ekf/meas/x/Div3                                                                                     */

    /* Block: est/ekf/meas/x/Div4                                                                                     */

    /* Block: est/ekf/meas/x/Div5                                                                                     */

    /* Block: est/ekf/meas/x/K1                                                                                       */
    /* Thresh_up = 0.0                                                                                                */
    /* Thresh_down = 0.0                                                                                              */
    x2cModel.blocks.sest.sekf.smeas.sx.bK1.Thresh_up = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sx.bK1.Thresh_down = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sx.bK1.Status = &RamTable_float32[4];

    /* Block: est/ekf/meas/x/K2                                                                                       */
    /* Thresh_up = 0.0                                                                                                */
    /* Thresh_down = 0.0                                                                                              */
    x2cModel.blocks.sest.sekf.smeas.sx.bK2.Thresh_up = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sx.bK2.Thresh_down = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sx.bK2.Status = &RamTable_float32[5];

    /* Block: est/ekf/meas/x/Mult37                                                                                   */

    /* Block: est/ekf/meas/x/Mult38                                                                                   */

    /* Block: est/ekf/meas/x/Mult39                                                                                   */

    /* Block: est/ekf/meas/x/Mult40                                                                                   */

    /* Block: est/ekf/meas/x/Mult41                                                                                   */

    /* Block: est/ekf/meas/x/Mult42                                                                                   */

    /* Block: est/ekf/meas/x/Mult43                                                                                   */

    /* Block: est/ekf/meas/x/Mult44                                                                                   */

    /* Block: est/ekf/meas/x/Mult45                                                                                   */

    /* Block: est/ekf/meas/x/Mult46                                                                                   */

    /* Block: est/ekf/meas/x/Sub10                                                                                    */

    /* Block: est/ekf/meas/x/Sub11                                                                                    */

    /* Block: est/ekf/meas/x/Sub7                                                                                     */

    /* Block: est/ekf/meas/x/Sub8                                                                                     */

    /* Block: est/ekf/meas/x/Sub9                                                                                     */

    /* Block: est/ekf/meas/x/c_0p0                                                                                    */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sx.bc_0p0.K = 0.0f;

    /* Block: est/ekf/meas/x/c_0p5                                                                                    */
    /* Value = 0.5                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sx.bc_0p5.K = 0.5f;

    /* Block: est/ekf/meas/x/c_3p84                                                                                   */
    /* Value = 3.84                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bc_3p84.K = 3.84f;

    /* Block: est/ekf/meas/x/gate                                                                                     */

    /* Block: est/ekf/meas/y/Add25                                                                                    */

    /* Block: est/ekf/meas/y/Add26                                                                                    */

    /* Block: est/ekf/meas/y/Add27                                                                                    */

    /* Block: est/ekf/meas/y/Add28                                                                                    */

    /* Block: est/ekf/meas/y/Add29                                                                                    */

    /* Block: est/ekf/meas/y/Add30                                                                                    */

    /* Block: est/ekf/meas/y/Add31                                                                                    */

    /* Block: est/ekf/meas/y/Add32                                                                                    */

    /* Block: est/ekf/meas/y/Div6                                                                                     */

    /* Block: est/ekf/meas/y/Div7                                                                                     */

    /* Block: est/ekf/meas/y/Div8                                                                                     */

    /* Block: est/ekf/meas/y/K1                                                                                       */
    /* Thresh_up = 0.0                                                                                                */
    /* Thresh_down = 0.0                                                                                              */
    x2cModel.blocks.sest.sekf.smeas.sy.bK1.Thresh_up = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sy.bK1.Thresh_down = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sy.bK1.Status = &RamTable_float32[6];

    /* Block: est/ekf/meas/y/K2                                                                                       */
    /* Thresh_up = 0.0                                                                                                */
    /* Thresh_down = 0.0                                                                                              */
    x2cModel.blocks.sest.sekf.smeas.sy.bK2.Thresh_up = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sy.bK2.Thresh_down = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sy.bK2.Status = &RamTable_float32[7];

    /* Block: est/ekf/meas/y/Mult47                                                                                   */

    /* Block: est/ekf/meas/y/Mult48                                                                                   */

    /* Block: est/ekf/meas/y/Mult49                                                                                   */

    /* Block: est/ekf/meas/y/Mult50                                                                                   */

    /* Block: est/ekf/meas/y/Mult51                                                                                   */

    /* Block: est/ekf/meas/y/Mult52                                                                                   */

    /* Block: est/ekf/meas/y/Mult53                                                                                   */

    /* Block: est/ekf/meas/y/Mult54                                                                                   */

    /* Block: est/ekf/meas/y/Mult55                                                                                   */

    /* Block: est/ekf/meas/y/Mult56                                                                                   */

    /* Block: est/ekf/meas/y/Mult57                                                                                   */

    /* Block: est/ekf/meas/y/Mult58                                                                                   */

    /* Block: est/ekf/meas/y/Mult59                                                                                   */

    /* Block: est/ekf/meas/y/Mult60                                                                                   */

    /* Block: est/ekf/meas/y/Sub12                                                                                    */

    /* Block: est/ekf/meas/y/Sub13                                                                                    */

    /* Block: est/ekf/meas/y/Sub14                                                                                    */

    /* Block: est/ekf/meas/y/Sub15                                                                                    */

    /* Block: est/ekf/meas/y/Sub16                                                                                    */

    /* Block: est/ekf/meas/y/Sub17                                                                                    */

    /* Block: est/ekf/meas/y/c_0p0                                                                                    */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bc_0p0.K = 0.0f;

    /* Block: est/ekf/meas/y/c_3p84                                                                                   */
    /* Value = 3.84                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bc_3p84.K = 3.84f;

    /* Block: est/ekf/meas/y/c_8p0                                                                                    */
    /* Value = 8.0                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bc_8p0.K = 8.0f;

    /* Block: est/ekf/meas/y/gate                                                                                     */

    /* Block: est/ekf/meas/z/Add33                                                                                    */

    /* Block: est/ekf/meas/z/Add34                                                                                    */

    /* Block: est/ekf/meas/z/Add35                                                                                    */

    /* Block: est/ekf/meas/z/Add36                                                                                    */

    /* Block: est/ekf/meas/z/Add37                                                                                    */

    /* Block: est/ekf/meas/z/Add38                                                                                    */

    /* Block: est/ekf/meas/z/Add39                                                                                    */

    /* Block: est/ekf/meas/z/Add40                                                                                    */

    /* Block: est/ekf/meas/z/Div10                                                                                    */

    /* Block: est/ekf/meas/z/Div11                                                                                    */

    /* Block: est/ekf/meas/z/Div9                                                                                     */

    /* Block: est/ekf/meas/z/K1                                                                                       */
    /* Thresh_up = 0.0                                                                                                */
    /* Thresh_down = 0.0                                                                                              */
    x2cModel.blocks.sest.sekf.smeas.sz.bK1.Thresh_up = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sz.bK1.Thresh_down = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sz.bK1.Status = &RamTable_float32[8];

    /* Block: est/ekf/meas/z/K2                                                                                       */
    /* Thresh_up = 0.0                                                                                                */
    /* Thresh_down = 0.0                                                                                              */
    x2cModel.blocks.sest.sekf.smeas.sz.bK2.Thresh_up = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sz.bK2.Thresh_down = 0.0f;
    x2cModel.blocks.sest.sekf.smeas.sz.bK2.Status = &RamTable_float32[9];

    /* Block: est/ekf/meas/z/Mult61                                                                                   */

    /* Block: est/ekf/meas/z/Mult62                                                                                   */

    /* Block: est/ekf/meas/z/Mult63                                                                                   */

    /* Block: est/ekf/meas/z/Mult64                                                                                   */

    /* Block: est/ekf/meas/z/Mult65                                                                                   */

    /* Block: est/ekf/meas/z/Mult66                                                                                   */

    /* Block: est/ekf/meas/z/Mult67                                                                                   */

    /* Block: est/ekf/meas/z/Mult68                                                                                   */

    /* Block: est/ekf/meas/z/Mult69                                                                                   */

    /* Block: est/ekf/meas/z/Mult70                                                                                   */

    /* Block: est/ekf/meas/z/Mult71                                                                                   */

    /* Block: est/ekf/meas/z/Mult72                                                                                   */

    /* Block: est/ekf/meas/z/Mult73                                                                                   */

    /* Block: est/ekf/meas/z/Mult74                                                                                   */

    /* Block: est/ekf/meas/z/Sub18                                                                                    */

    /* Block: est/ekf/meas/z/Sub19                                                                                    */

    /* Block: est/ekf/meas/z/Sub20                                                                                    */

    /* Block: est/ekf/meas/z/Sub21                                                                                    */

    /* Block: est/ekf/meas/z/Sub22                                                                                    */

    /* Block: est/ekf/meas/z/Sub23                                                                                    */

    /* Block: est/ekf/meas/z/c_0p0                                                                                    */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bc_0p0.K = 0.0f;

    /* Block: est/ekf/meas/z/c_0p5                                                                                    */
    /* Value = 0.5                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bc_0p5.K = 0.5f;

    /* Block: est/ekf/meas/z/c_3p84                                                                                   */
    /* Value = 3.84                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bc_3p84.K = 3.84f;

    /* Block: est/ekf/meas/z/gate                                                                                     */

    /* Block: est/ekf/one                                                                                             */
    /* Gain = 1.0                                                                                                     */
    x2cModel.blocks.sest.sekf.bone.V = 1.0f;

    /* Block: est/ekf/phi_acc0                                                                                        */

    /* Block: est/ekf/phi_k                                                                                           */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sekf.bphi_k.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sekf.bphi_k.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sekf.bphi_k.Status = &RamTable_float32[10];

    /* Block: est/ekf/phi_z                                                                                           */

    /* Block: est/ekf/prop/Add1                                                                                       */

    /* Block: est/ekf/prop/Add10                                                                                      */

    /* Block: est/ekf/prop/Add11                                                                                      */

    /* Block: est/ekf/prop/Add12                                                                                      */

    /* Block: est/ekf/prop/Add13                                                                                      */

    /* Block: est/ekf/prop/Add14                                                                                      */

    /* Block: est/ekf/prop/Add15                                                                                      */

    /* Block: est/ekf/prop/Add16                                                                                      */

    /* Block: est/ekf/prop/Add2                                                                                       */

    /* Block: est/ekf/prop/Add3                                                                                       */

    /* Block: est/ekf/prop/Add4                                                                                       */

    /* Block: est/ekf/prop/Add5                                                                                       */

    /* Block: est/ekf/prop/Add6                                                                                       */

    /* Block: est/ekf/prop/Add7                                                                                       */

    /* Block: est/ekf/prop/Add8                                                                                       */

    /* Block: est/ekf/prop/Add9                                                                                       */

    /* Block: est/ekf/prop/Cos1                                                                                       */

    /* Block: est/ekf/prop/Cos2                                                                                       */

    /* Block: est/ekf/prop/Div1                                                                                       */

    /* Block: est/ekf/prop/Div2                                                                                       */

    /* Block: est/ekf/prop/Gain10                                                                                     */
    /* Gain = 0.01                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain10.V = 0.01f;

    /* Block: est/ekf/prop/Gain3                                                                                      */
    /* Gain = 2.0                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bGain3.V = 2.0f;

    /* Block: est/ekf/prop/Gain4                                                                                      */
    /* Gain = 5.14803e-6                                                                                              */
    x2cModel.blocks.sest.sekf.sprop.bGain4.V = 0.00000514803f;

    /* Block: est/ekf/prop/Gain5                                                                                      */
    /* Gain = 0.01                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain5.V = 0.01f;

    /* Block: est/ekf/prop/Gain6                                                                                      */
    /* Gain = 0.01                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain6.V = 0.01f;

    /* Block: est/ekf/prop/Gain7                                                                                      */
    /* Gain = 2.0                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bGain7.V = 2.0f;

    /* Block: est/ekf/prop/Gain8                                                                                      */
    /* Gain = 0.01                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain8.V = 0.01f;

    /* Block: est/ekf/prop/Gain9                                                                                      */
    /* Gain = 0.01                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain9.V = 0.01f;

    /* Block: est/ekf/prop/Mult1                                                                                      */

    /* Block: est/ekf/prop/Mult10                                                                                     */

    /* Block: est/ekf/prop/Mult11                                                                                     */

    /* Block: est/ekf/prop/Mult12                                                                                     */

    /* Block: est/ekf/prop/Mult13                                                                                     */

    /* Block: est/ekf/prop/Mult14                                                                                     */

    /* Block: est/ekf/prop/Mult15                                                                                     */

    /* Block: est/ekf/prop/Mult16                                                                                     */

    /* Block: est/ekf/prop/Mult17                                                                                     */

    /* Block: est/ekf/prop/Mult18                                                                                     */

    /* Block: est/ekf/prop/Mult19                                                                                     */

    /* Block: est/ekf/prop/Mult2                                                                                      */

    /* Block: est/ekf/prop/Mult20                                                                                     */

    /* Block: est/ekf/prop/Mult3                                                                                      */

    /* Block: est/ekf/prop/Mult4                                                                                      */

    /* Block: est/ekf/prop/Mult5                                                                                      */

    /* Block: est/ekf/prop/Mult6                                                                                      */

    /* Block: est/ekf/prop/Mult7                                                                                      */

    /* Block: est/ekf/prop/Mult8                                                                                      */

    /* Block: est/ekf/prop/Mult9                                                                                      */

    /* Block: est/ekf/prop/Negation3                                                                                  */

    /* Block: est/ekf/prop/Sin1                                                                                       */

    /* Block: est/ekf/prop/Sin2                                                                                       */

    /* Block: est/ekf/prop/Sub1                                                                                       */

    /* Block: est/ekf/prop/Sub2                                                                                       */

    /* Block: est/ekf/prop/c_1em06                                                                                    */
    /* Value = 1.0e-6                                                                                                 */
    x2cModel.blocks.sest.sekf.sprop.bc_1em06.K = 0.000001f;

    /* Block: est/ekf/prop/c_1p0                                                                                      */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bc_1p0.K = 1.0f;

    /* Block: est/ekf/prop/c_6p148034394395376em06                                                                    */
    /* Value = 6.14803e-6                                                                                             */
    x2cModel.blocks.sest.sekf.sprop.bc_6p148034394395376em06.K = 0.00000614803f;

    /* Block: est/ekf/started                                                                                         */

    /* Block: est/ekf/theta_acc0                                                                                      */

    /* Block: est/ekf/theta_k                                                                                         */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sekf.btheta_k.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sekf.btheta_k.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sekf.btheta_k.Status = &RamTable_float32[11];

    /* Block: est/ekf/theta_z                                                                                         */

    /* Block: est/first                                                                                               */

    /* Block: est/gps/Abs1                                                                                            */

    /* Block: est/gps/Abs2                                                                                            */

    /* Block: est/gps/Abs3                                                                                            */

    /* Block: est/gps/Add41                                                                                           */

    /* Block: est/gps/Add42                                                                                           */

    /* Block: est/gps/Add43                                                                                           */

    /* Block: est/gps/Add44                                                                                           */

    /* Block: est/gps/Add45                                                                                           */

    /* Block: est/gps/Add46                                                                                           */

    /* Block: est/gps/AutoSwitch1                                                                                     */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sgps.bAutoSwitch1.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sgps.bAutoSwitch1.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sgps.bAutoSwitch1.Status = &RamTable_float32[12];

    /* Block: est/gps/AutoSwitch2                                                                                     */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sgps.bAutoSwitch2.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sgps.bAutoSwitch2.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sgps.bAutoSwitch2.Status = &RamTable_float32[13];

    /* Block: est/gps/AutoSwitch3                                                                                     */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sgps.bAutoSwitch3.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sgps.bAutoSwitch3.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sgps.bAutoSwitch3.Status = &RamTable_float32[14];

    /* Block: est/gps/Cos5                                                                                            */

    /* Block: est/gps/Cos6                                                                                            */

    /* Block: est/gps/Div12                                                                                           */

    /* Block: est/gps/Div13                                                                                           */

    /* Block: est/gps/Gain17                                                                                          */
    /* Gain = 9.81                                                                                                    */
    x2cModel.blocks.sest.sgps.bGain17.V = 9.81f;

    /* Block: est/gps/Gain18                                                                                          */
    /* Gain = 0.01                                                                                                    */
    x2cModel.blocks.sest.sgps.bGain18.V = 0.01f;

    /* Block: est/gps/Gain19                                                                                          */
    /* Gain = 0.01                                                                                                    */
    x2cModel.blocks.sest.sgps.bGain19.V = 0.01f;

    /* Block: est/gps/Gain20                                                                                          */
    /* Gain = 0.01                                                                                                    */
    x2cModel.blocks.sest.sgps.bGain20.V = 0.01f;

    /* Block: est/gps/Gain21                                                                                          */
    /* Gain = 0.5                                                                                                     */
    x2cModel.blocks.sest.sgps.bGain21.V = 0.5f;

    /* Block: est/gps/Gain22                                                                                          */
    /* Gain = 0.5                                                                                                     */
    x2cModel.blocks.sest.sgps.bGain22.V = 0.5f;

    /* Block: est/gps/Gain23                                                                                          */
    /* Gain = 0.5                                                                                                     */
    x2cModel.blocks.sest.sgps.bGain23.V = 0.5f;

    /* Block: est/gps/Mult75                                                                                          */

    /* Block: est/gps/Mult76                                                                                          */

    /* Block: est/gps/Sin5                                                                                            */

    /* Block: est/gps/Sin6                                                                                            */

    /* Block: est/gps/Sub24                                                                                           */

    /* Block: est/gps/Sub25                                                                                           */

    /* Block: est/gps/Sub26                                                                                           */

    /* Block: est/gps/Sub27                                                                                           */

    /* Block: est/gps/Sub28                                                                                           */

    /* Block: est/gps/Vg_safe                                                                                         */

    /* Block: est/gps/c_0p0                                                                                           */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.sest.sgps.bc_0p0.K = 0.0f;

    /* Block: est/gps/c_1p0                                                                                           */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.sest.sgps.bc_1p0.K = 1.0f;

    /* Block: est/gps/c_5p0                                                                                           */
    /* Value = 5.0                                                                                                    */
    x2cModel.blocks.sest.sgps.bc_5p0.K = 5.0f;

    /* Block: est/gps/chi                                                                                             */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sgps.bchi.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sgps.bchi.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sgps.bchi.Status = &RamTable_float32[15];

    /* Block: est/gps/chi_corr                                                                                        */

    /* Block: est/gps/chi_pred                                                                                        */

    /* Block: est/gps/chi_z                                                                                           */

    /* Block: est/gps/first                                                                                           */

    /* Block: est/gps/gps_chi_z                                                                                       */

    /* Block: est/gps/gps_chi_z_in                                                                                    */
    /* Gain = 1.0                                                                                                     */
    x2cModel.blocks.sest.sgps.bgps_chi_z_in.V = 1.0f;

    /* Block: est/gps/gps_e_z                                                                                         */

    /* Block: est/gps/gps_e_z_in                                                                                      */
    /* Gain = 1.0                                                                                                     */
    x2cModel.blocks.sest.sgps.bgps_e_z_in.V = 1.0f;

    /* Block: est/gps/gps_n_z                                                                                         */

    /* Block: est/gps/gps_n_z_in                                                                                      */
    /* Gain = 1.0                                                                                                     */
    x2cModel.blocks.sest.sgps.bgps_n_z_in.V = 1.0f;

    /* Block: est/gps/new_fix                                                                                         */
    /* Thresh_up = 1.0e-6                                                                                             */
    /* Thresh_down = 1.0e-6                                                                                           */
    x2cModel.blocks.sest.sgps.bnew_fix.Thresh_up = 0.000001f;
    x2cModel.blocks.sest.sgps.bnew_fix.Thresh_down = 0.000001f;
    x2cModel.blocks.sest.sgps.bnew_fix.Status = &RamTable_float32[16];

    /* Block: est/gps/one                                                                                             */
    /* Gain = 1.0                                                                                                     */
    x2cModel.blocks.sest.sgps.bone.V = 1.0f;

    /* Block: est/gps/pe                                                                                              */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sgps.bpe.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sgps.bpe.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sgps.bpe.Status = &RamTable_float32[17];

    /* Block: est/gps/pe_z                                                                                            */

    /* Block: est/gps/pn                                                                                              */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.sgps.bpn.Thresh_up = 0.5f;
    x2cModel.blocks.sest.sgps.bpn.Thresh_down = 0.5f;
    x2cModel.blocks.sest.sgps.bpn.Status = &RamTable_float32[18];

    /* Block: est/gps/pn_z                                                                                            */

    /* Block: est/gps/started                                                                                         */

    /* Block: est/gps/uSub1                                                                                           */

    /* Block: est/gps/uSub2                                                                                           */

    /* Block: est/h                                                                                                   */
    /* Gain = 0.0803791                                                                                               */
    x2cModel.blocks.sest.bh.V = 0.0803791f;

    /* Block: est/one                                                                                                 */
    /* Gain = 1.0                                                                                                     */
    x2cModel.blocks.sest.bone.V = 1.0f;

    /* Block: est/p                                                                                                   */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.bp.Thresh_up = 0.5f;
    x2cModel.blocks.sest.bp.Thresh_down = 0.5f;
    x2cModel.blocks.sest.bp.Status = &RamTable_float32[19];

    /* Block: est/p_a                                                                                                 */
    /* Gain = 0.28461                                                                                                 */
    x2cModel.blocks.sest.bp_a.V = 0.28461f;

    /* Block: est/p_b                                                                                                 */
    /* Gain = 0.71539                                                                                                 */
    x2cModel.blocks.sest.bp_b.V = 0.71539f;

    /* Block: est/p_mix                                                                                               */

    /* Block: est/p_z                                                                                                 */

    /* Block: est/pd                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.bpd.Thresh_up = 0.5f;
    x2cModel.blocks.sest.bpd.Thresh_down = 0.5f;
    x2cModel.blocks.sest.bpd.Status = &RamTable_float32[20];

    /* Block: est/pd_a                                                                                                */
    /* Gain = 0.881911                                                                                                */
    x2cModel.blocks.sest.bpd_a.V = 0.881911f;

    /* Block: est/pd_b                                                                                                */
    /* Gain = 0.118089                                                                                                */
    x2cModel.blocks.sest.bpd_b.V = 0.118089f;

    /* Block: est/pd_mix                                                                                              */

    /* Block: est/pd_z                                                                                                */

    /* Block: est/ps                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.bps.Thresh_up = 0.5f;
    x2cModel.blocks.sest.bps.Thresh_down = 0.5f;
    x2cModel.blocks.sest.bps.Status = &RamTable_float32[21];

    /* Block: est/ps_a                                                                                                */
    /* Gain = 0.881911                                                                                                */
    x2cModel.blocks.sest.bps_a.V = 0.881911f;

    /* Block: est/ps_b                                                                                                */
    /* Gain = 0.118089                                                                                                */
    x2cModel.blocks.sest.bps_b.V = 0.118089f;

    /* Block: est/ps_mix                                                                                              */

    /* Block: est/ps_z                                                                                                */

    /* Block: est/q                                                                                                   */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.bq.Thresh_up = 0.5f;
    x2cModel.blocks.sest.bq.Thresh_down = 0.5f;
    x2cModel.blocks.sest.bq.Status = &RamTable_float32[22];

    /* Block: est/q_a                                                                                                 */
    /* Gain = 0.28461                                                                                                 */
    x2cModel.blocks.sest.bq_a.V = 0.28461f;

    /* Block: est/q_b                                                                                                 */
    /* Gain = 0.71539                                                                                                 */
    x2cModel.blocks.sest.bq_b.V = 0.71539f;

    /* Block: est/q_mix                                                                                               */

    /* Block: est/q_z                                                                                                 */

    /* Block: est/r                                                                                                   */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sest.br.Thresh_up = 0.5f;
    x2cModel.blocks.sest.br.Thresh_down = 0.5f;
    x2cModel.blocks.sest.br.Status = &RamTable_float32[23];

    /* Block: est/r_a                                                                                                 */
    /* Gain = 0.28461                                                                                                 */
    x2cModel.blocks.sest.br_a.V = 0.28461f;

    /* Block: est/r_b                                                                                                 */
    /* Gain = 0.71539                                                                                                 */
    x2cModel.blocks.sest.br_b.V = 0.71539f;

    /* Block: est/r_mix                                                                                               */

    /* Block: est/r_z                                                                                                 */

    /* Block: est/started                                                                                             */

    /* Block: guide/c_0p0                                                                                             */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.sguide.bc_0p0.K = 0.0f;

    /* Block: guide/chi_c                                                                                             */

    /* Block: guide/chi_err                                                                                           */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sguide.bchi_err.Thresh_up = 0.5f;
    x2cModel.blocks.sguide.bchi_err.Thresh_down = 0.5f;
    x2cModel.blocks.sguide.bchi_err.Status = &RamTable_float32[24];

    /* Block: guide/chi_err_path                                                                                      */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sguide.bchi_err_path.Thresh_up = 0.5f;
    x2cModel.blocks.sguide.bchi_err_path.Thresh_down = 0.5f;
    x2cModel.blocks.sguide.bchi_err_path.Status = &RamTable_float32[25];

    /* Block: guide/h_c                                                                                               */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sguide.bh_c.Thresh_up = 0.5f;
    x2cModel.blocks.sguide.bh_c.Thresh_down = 0.5f;
    x2cModel.blocks.sguide.bh_c.Status = &RamTable_float32[26];

    /* Block: guide/h_path                                                                                            */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sguide.bh_path.Thresh_up = 0.5f;
    x2cModel.blocks.sguide.bh_path.Thresh_down = 0.5f;
    x2cModel.blocks.sguide.bh_path.Status = &RamTable_float32[27];

    /* Block: guide/line/Add47                                                                                        */

    /* Block: guide/line/Add48                                                                                        */

    /* Block: guide/line/Add49                                                                                        */

    /* Block: guide/line/Atan21                                                                                       */

    /* Block: guide/line/Cos7                                                                                         */

    /* Block: guide/line/Div14                                                                                        */

    /* Block: guide/line/Div15                                                                                        */

    /* Block: guide/line/Div16                                                                                        */

    /* Block: guide/line/Gain24                                                                                       */
    /* Gain = 0.02                                                                                                    */
    x2cModel.blocks.sguide.sline.bGain24.V = 0.02f;

    /* Block: guide/line/Gain25                                                                                       */
    /* Gain = 0.666667                                                                                                */
    x2cModel.blocks.sguide.sline.bGain25.V = 0.666667f;

    /* Block: guide/line/Mult77                                                                                       */

    /* Block: guide/line/Mult78                                                                                       */

    /* Block: guide/line/Mult79                                                                                       */

    /* Block: guide/line/Mult80                                                                                       */

    /* Block: guide/line/Mult81                                                                                       */

    /* Block: guide/line/Mult82                                                                                       */

    /* Block: guide/line/Mult83                                                                                       */

    /* Block: guide/line/Mult84                                                                                       */

    /* Block: guide/line/Mult85                                                                                       */

    /* Block: guide/line/Mult86                                                                                       */

    /* Block: guide/line/Mult87                                                                                       */

    /* Block: guide/line/Negation7                                                                                    */

    /* Block: guide/line/Negation8                                                                                    */

    /* Block: guide/line/Sin7                                                                                         */

    /* Block: guide/line/Sqrt1                                                                                        */

    /* Block: guide/line/Sub29                                                                                        */

    /* Block: guide/line/Sub30                                                                                        */

    /* Block: guide/line/Sub31                                                                                        */

    /* Block: guide/line/Sub32                                                                                        */

    /* Block: guide/line/Sub33                                                                                        */

    /* Block: guide/line/Sub34                                                                                        */

    /* Block: guide/line/Sub35                                                                                        */

    /* Block: guide/line/c_1p0                                                                                        */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.sguide.sline.bc_1p0.K = 1.0f;

    /* Block: guide/line/chi_q                                                                                        */

    /* Block: guide/line/qne                                                                                          */

    /* Block: guide/line/uSub3                                                                                        */

    /* Block: guide/orbit/Add50                                                                                       */

    /* Block: guide/orbit/Add51                                                                                       */

    /* Block: guide/orbit/Add52                                                                                       */

    /* Block: guide/orbit/Atan22                                                                                      */

    /* Block: guide/orbit/Atan23                                                                                      */

    /* Block: guide/orbit/Div17                                                                                       */

    /* Block: guide/orbit/Div18                                                                                       */

    /* Block: guide/orbit/Gain26                                                                                      */
    /* Gain = 2.0                                                                                                     */
    x2cModel.blocks.sguide.sorbit.bGain26.V = 2.0f;

    /* Block: guide/orbit/Gain27                                                                                      */
    /* Gain = 9.81                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bGain27.V = 9.81f;

    /* Block: guide/orbit/Mult88                                                                                      */

    /* Block: guide/orbit/Mult89                                                                                      */

    /* Block: guide/orbit/Mult90                                                                                      */

    /* Block: guide/orbit/Mult91                                                                                      */

    /* Block: guide/orbit/Mult92                                                                                      */

    /* Block: guide/orbit/Negation9                                                                                   */

    /* Block: guide/orbit/Sub36                                                                                       */

    /* Block: guide/orbit/Sub37                                                                                       */

    /* Block: guide/orbit/Sub38                                                                                       */

    /* Block: guide/orbit/c_0p0                                                                                       */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bc_0p0.K = 0.0f;

    /* Block: guide/orbit/c_1p0                                                                                       */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bc_1p0.K = 1.0f;

    /* Block: guide/orbit/c_1p5707963267948966                                                                        */
    /* Value = 1.5708                                                                                                 */
    x2cModel.blocks.sguide.sorbit.bc_1p5707963267948966.K = 1.5708f;

    /* Block: guide/orbit/chi_err                                                                                     */

    /* Block: guide/orbit/dist                                                                                        */

    /* Block: guide/orbit/uSub4                                                                                       */

    /* Block: guide/orbit/varphi                                                                                      */

    /* Block: guide/phi_ff                                                                                            */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sguide.bphi_ff.Thresh_up = 0.5f;
    x2cModel.blocks.sguide.bphi_ff.Thresh_down = 0.5f;
    x2cModel.blocks.sguide.bphi_ff.Status = &RamTable_float32[28];

    /* Block: guide/phi_ff_path                                                                                       */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sguide.bphi_ff_path.Thresh_up = 0.5f;
    x2cModel.blocks.sguide.bphi_ff_path.Thresh_down = 0.5f;
    x2cModel.blocks.sguide.bphi_ff_path.Status = &RamTable_float32[29];

    /* Block: guide/uSub5                                                                                             */

    /* Block: guide/uSub6                                                                                             */

    /* Block: lat/Add53                                                                                               */

    /* Block: lat/Gain28                                                                                              */
    /* Gain = 1.5                                                                                                     */
    x2cModel.blocks.slat.bGain28.V = 1.5f;

    /* Block: lat/Gain29                                                                                              */
    /* Gain = 0.0165722                                                                                               */
    x2cModel.blocks.slat.bGain29.V = 0.0165722f;

    /* Block: lat/Sub39                                                                                               */

    /* Block: lat/Sub40                                                                                               */

    /* Block: lat/c_0p0                                                                                               */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.slat.bc_0p0.K = 0.0f;

    /* Block: lat/c_0p7853981633974483                                                                                */
    /* Value = 0.785398                                                                                               */
    x2cModel.blocks.slat.bc_0p7853981633974483.K = 0.785398f;

    /* Block: lat/c_m0p7853981633974483                                                                               */
    /* Value = -0.785398                                                                                              */
    x2cModel.blocks.slat.bc_m0p7853981633974483.K = -0.785398f;

    /* Block: lat/course_pi                                                                                           */
    /* Kp = 3.0581                                                                                                    */
    /* Ki = 0.917431                                                                                                  */
    /* initHandling = initialize integral                                                                             */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.slat.bcourse_pi.b0 = 0.00917431f;
    x2cModel.blocks.slat.bcourse_pi.b1 = 3.0581f;
    x2cModel.blocks.slat.bcourse_pi.i_old = 0.0f;
    x2cModel.blocks.slat.bcourse_pi.enable_old = 0u;
    x2cModel.blocks.slat.bcourse_pi.initHandling = 0u;

    /* Block: lat/delta_a                                                                                             */
    /* max = 0.785398                                                                                                 */
    /* min = -0.785398                                                                                                */
    x2cModel.blocks.slat.bdelta_a.max = 0.785398f;
    x2cModel.blocks.slat.bdelta_a.min = -0.785398f;

    /* Block: lat/delta_r                                                                                             */
    /* max = 0.785398                                                                                                 */
    /* min = -0.785398                                                                                                */
    x2cModel.blocks.slat.bdelta_r.max = 0.785398f;
    x2cModel.blocks.slat.bdelta_r.min = -0.785398f;

    /* Block: lat/enable                                                                                              */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.slat.benable.K = 1u;

    /* Block: lat/phi_c                                                                                               */
    /* max = 0.785398                                                                                                 */
    /* min = -0.785398                                                                                                */
    x2cModel.blocks.slat.bphi_c.max = 0.785398f;
    x2cModel.blocks.slat.bphi_c.min = -0.785398f;

    /* Block: lat/washout                                                                                             */
    /* b1 = 0.196367                                                                                                  */
    /* b0 = -0.196367                                                                                                 */
    /* a0 = -0.995498                                                                                                 */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.slat.bwashout.b0 = -0.196367f;
    x2cModel.blocks.slat.bwashout.b1 = 0.196367f;
    x2cModel.blocks.slat.bwashout.a0 = -0.995498f;
    x2cModel.blocks.slat.bwashout.in_old = 0.0f;

    /* Block: lon/Add54                                                                                               */

    /* Block: lon/B_pi                                                                                                */
    /* Kp = 3.0e-4                                                                                                    */
    /* Ki = 4.0e-5                                                                                                    */
    /* initHandling = initialize integral                                                                             */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.slon.bB_pi.b0 = 0.0000004f;
    x2cModel.blocks.slon.bB_pi.b1 = 0.0003f;
    x2cModel.blocks.slon.bB_pi.i_old = 0.0f;
    x2cModel.blocks.slon.bB_pi.enable_old = 0u;
    x2cModel.blocks.slon.bB_pi.initHandling = 0u;

    /* Block: lon/E_pi                                                                                                */
    /* Kp = 1.0e-4                                                                                                    */
    /* Ki = 2.0e-5                                                                                                    */
    /* initHandling = initialize output                                                                               */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.slon.bE_pi.b0 = 0.0000002f;
    x2cModel.blocks.slon.bE_pi.b1 = 0.0001f;
    x2cModel.blocks.slon.bE_pi.i_old = 0.0f;
    x2cModel.blocks.slon.bE_pi.enable_old = 0u;
    x2cModel.blocks.slon.bE_pi.initHandling = 1u;

    /* Block: lon/Gain30                                                                                              */
    /* Gain = 5.5                                                                                                     */
    x2cModel.blocks.slon.bGain30.V = 5.5f;

    /* Block: lon/Gain31                                                                                              */
    /* Gain = 107.91                                                                                                  */
    x2cModel.blocks.slon.bGain31.V = 107.91f;

    /* Block: lon/Gain32                                                                                              */
    /* Gain = -4.5                                                                                                    */
    x2cModel.blocks.slon.bGain32.V = -4.5f;

    /* Block: lon/Gain33                                                                                              */
    /* Gain = -0.481437                                                                                               */
    x2cModel.blocks.slon.bGain33.V = -0.481437f;

    /* Block: lon/Mult93                                                                                              */

    /* Block: lon/Mult94                                                                                              */

    /* Block: lon/Sub41                                                                                               */

    /* Block: lon/Sub42                                                                                               */

    /* Block: lon/Sub43                                                                                               */

    /* Block: lon/Sub44                                                                                               */

    /* Block: lon/Sub45                                                                                               */

    /* Block: lon/Sub46                                                                                               */

    /* Block: lon/Sub47                                                                                               */

    /* Block: lon/Va_pi                                                                                               */
    /* Kp = 0.158606                                                                                                  */
    /* Ki = 0.105469                                                                                                  */
    /* initHandling = initialize output                                                                               */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.slon.bVa_pi.b0 = 0.00105469f;
    x2cModel.blocks.slon.bVa_pi.b1 = 0.158606f;
    x2cModel.blocks.slon.bVa_pi.i_old = 0.0f;
    x2cModel.blocks.slon.bVa_pi.enable_old = 0u;
    x2cModel.blocks.slon.bVa_pi.initHandling = 1u;

    /* Block: lon/alt_pi                                                                                              */
    /* Kp = 0.0465131                                                                                                 */
    /* Ki = 0.0103363                                                                                                 */
    /* initHandling = initialize integral                                                                             */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.slon.balt_pi.b0 = 0.000103363f;
    x2cModel.blocks.slon.balt_pi.b1 = 0.0465131f;
    x2cModel.blocks.slon.balt_pi.i_old = 0.0f;
    x2cModel.blocks.slon.balt_pi.enable_old = 0u;
    x2cModel.blocks.slon.balt_pi.initHandling = 0u;

    /* Block: lon/c_0p0                                                                                               */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.slon.bc_0p0.K = 0.0f;

    /* Block: lon/c_0p5235987755982988                                                                                */
    /* Value = 0.523599                                                                                               */
    x2cModel.blocks.slon.bc_0p5235987755982988.K = 0.523599f;

    /* Block: lon/c_0p7735177207435225                                                                                */
    /* Value = 0.773518                                                                                               */
    x2cModel.blocks.slon.bc_0p7735177207435225.K = 0.773518f;

    /* Block: lon/c_1p0                                                                                               */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.slon.bc_1p0.K = 1.0f;

    /* Block: lon/c_m0p5235987755982988                                                                               */
    /* Value = -0.523599                                                                                              */
    x2cModel.blocks.slon.bc_m0p5235987755982988.K = -0.523599f;

    /* Block: lon/delta_e                                                                                             */
    /* max = 0.785398                                                                                                 */
    /* min = -0.785398                                                                                                */
    x2cModel.blocks.slon.bdelta_e.max = 0.785398f;
    x2cModel.blocks.slon.bdelta_e.min = -0.785398f;

    /* Block: lon/delta_t                                                                                             */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.slon.bdelta_t.Thresh_up = 0.5f;
    x2cModel.blocks.slon.bdelta_t.Thresh_down = 0.5f;
    x2cModel.blocks.slon.bdelta_t.Status = &RamTable_float32[30];

    /* Block: lon/enable                                                                                              */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.slon.benable.K = 1u;

    /* Block: lon/h_err_sat                                                                                           */
    /* max = 15.0                                                                                                     */
    /* min = -15.0                                                                                                    */
    x2cModel.blocks.slon.bh_err_sat.max = 15.0f;
    x2cModel.blocks.slon.bh_err_sat.min = -15.0f;

    /* Block: lon/theta_c                                                                                             */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.slon.btheta_c.Thresh_up = 0.5f;
    x2cModel.blocks.slon.btheta_c.Thresh_down = 0.5f;
    x2cModel.blocks.slon.btheta_c.Status = &RamTable_float32[31];

    /* Block: sel/Va                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.bVa.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.bVa.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.bVa.Status = &RamTable_float32[32];

    /* Block: sel/Vg                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.bVg.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.bVg.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.bVg.Status = &RamTable_float32[33];

    /* Block: sel/chi                                                                                                 */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.bchi.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.bchi.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.bchi.Status = &RamTable_float32[34];

    /* Block: sel/h                                                                                                   */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.bh.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.bh.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.bh.Status = &RamTable_float32[35];

    /* Block: sel/p                                                                                                   */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.bp.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.bp.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.bp.Status = &RamTable_float32[36];

    /* Block: sel/pe                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.bpe.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.bpe.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.bpe.Status = &RamTable_float32[37];

    /* Block: sel/phi                                                                                                 */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.bphi.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.bphi.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.bphi.Status = &RamTable_float32[38];

    /* Block: sel/pn                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.bpn.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.bpn.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.bpn.Status = &RamTable_float32[39];

    /* Block: sel/q                                                                                                   */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.bq.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.bq.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.bq.Status = &RamTable_float32[40];

    /* Block: sel/r                                                                                                   */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.br.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.br.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.br.Status = &RamTable_float32[41];

    /* Block: sel/theta                                                                                               */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.ssel.btheta.Thresh_up = 0.5f;
    x2cModel.blocks.ssel.btheta.Thresh_down = 0.5f;
    x2cModel.blocks.ssel.btheta.Status = &RamTable_float32[42];


    /* Initialize RAM table content */
    initRamTables();

    /******************************************************************************************************************/
    /**                                              Initialize Inports                                              **/
    /******************************************************************************************************************/
    x2cModel.inports.baccel_x = (float32)0;
    x2cModel.inports.baccel_y = (float32)0;
    x2cModel.inports.baccel_z = (float32)0;
    x2cModel.inports.bcmd_Va = (float32)0;
    x2cModel.inports.bcmd_chi = (float32)0;
    x2cModel.inports.bcmd_h = (float32)0;
    x2cModel.inports.bdiff_pres = (float32)0;
    x2cModel.inports.bgps_Vg = (float32)0;
    x2cModel.inports.bgps_course = (float32)0;
    x2cModel.inports.bgps_e = (float32)0;
    x2cModel.inports.bgps_h = (float32)0;
    x2cModel.inports.bgps_n = (float32)0;
    x2cModel.inports.bgyro_x = (float32)0;
    x2cModel.inports.bgyro_y = (float32)0;
    x2cModel.inports.bgyro_z = (float32)0;
    x2cModel.inports.bmode_est = (float32)0;
    x2cModel.inports.bmode_guide = (float32)0;
    x2cModel.inports.bmode_lon = (float32)0;
    x2cModel.inports.bpath_c_d = (float32)0;
    x2cModel.inports.bpath_c_e = (float32)0;
    x2cModel.inports.bpath_c_n = (float32)0;
    x2cModel.inports.bpath_lambda = (float32)0;
    x2cModel.inports.bpath_q_d = (float32)0;
    x2cModel.inports.bpath_q_e = (float32)0;
    x2cModel.inports.bpath_q_n = (float32)0;
    x2cModel.inports.bpath_r_d = (float32)0;
    x2cModel.inports.bpath_r_e = (float32)0;
    x2cModel.inports.bpath_r_n = (float32)0;
    x2cModel.inports.bpath_rho = (float32)0;
    x2cModel.inports.bpath_type = (float32)0;
    x2cModel.inports.bstatic_pres = (float32)0;
    x2cModel.inports.btrue_Va = (float32)0;
    x2cModel.inports.btrue_Vg = (float32)0;
    x2cModel.inports.btrue_chi = (float32)0;
    x2cModel.inports.btrue_h = (float32)0;
    x2cModel.inports.btrue_p = (float32)0;
    x2cModel.inports.btrue_pe = (float32)0;
    x2cModel.inports.btrue_phi = (float32)0;
    x2cModel.inports.btrue_pn = (float32)0;
    x2cModel.inports.btrue_q = (float32)0;
    x2cModel.inports.btrue_r = (float32)0;
    x2cModel.inports.btrue_theta = (float32)0;

    /******************************************************************************************************************/
    /**                                               Link Block Inputs                                              **/
    /******************************************************************************************************************/

    /* Block Gain1                                                                                                    */
    x2cModel.blocks.sest.bGain1.In =
        &x2cModel.blocks.sest.bpd.Out;

    /* Block Va                                                                                                       */
    x2cModel.blocks.sest.bVa.In =
        &x2cModel.blocks.sest.bGain1.Out;

    /* Block Vg                                                                                                       */
    x2cModel.blocks.sest.bVg.In1 =
        &x2cModel.inports.bgps_Vg;
    x2cModel.blocks.sest.bVg.Switch =
        &x2cModel.blocks.sest.bfirst.Out;
    x2cModel.blocks.sest.bVg.In3 =
        &x2cModel.blocks.sest.bVg_mix.Out;

    /* Block Vg_a                                                                                                     */
    x2cModel.blocks.sest.bVg_a.In =
        &x2cModel.blocks.sest.bVg_z.Out;

    /* Block Vg_b                                                                                                     */
    x2cModel.blocks.sest.bVg_b.In =
        &x2cModel.inports.bgps_Vg;

    /* Block Vg_mix                                                                                                   */
    x2cModel.blocks.sest.bVg_mix.In1 =
        &x2cModel.blocks.sest.bVg_a.Out;
    x2cModel.blocks.sest.bVg_mix.In2 =
        &x2cModel.blocks.sest.bVg_b.Out;

    /* Block Vg_z                                                                                                     */
    x2cModel.blocks.sest.bVg_z.In =
        &x2cModel.blocks.sest.bVg.Out;

    /* Block c_1p0                                                                                                    */

    /* Block Gain2                                                                                                    */
    x2cModel.blocks.sest.sekf.bGain2.In =
        &x2cModel.inports.baccel_x;

    /* Block Negation1                                                                                                */
    x2cModel.blocks.sest.sekf.bNegation1.In =
        &x2cModel.inports.baccel_y;

    /* Block Negation2                                                                                                */
    x2cModel.blocks.sest.sekf.bNegation2.In =
        &x2cModel.inports.baccel_z;

    /* Block P11_k                                                                                                    */
    x2cModel.blocks.sest.sekf.bP11_k.In1 =
        &x2cModel.blocks.sest.sekf.bc_0p030461741978670857.Out;
    x2cModel.blocks.sest.sekf.bP11_k.Switch =
        &x2cModel.blocks.sest.sekf.bfirst.Out;
    x2cModel.blocks.sest.sekf.bP11_k.In3 =
        &x2cModel.blocks.sest.sekf.bP11_z.Out;

    /* Block P11_z                                                                                                    */
    x2cModel.blocks.sest.sekf.bP11_z.In =
        &x2cModel.blocks.sest.sekf.smeas.sz.bSub21.Out;

    /* Block P12_k                                                                                                    */
    x2cModel.blocks.sest.sekf.bP12_k.In1 =
        &x2cModel.blocks.sest.sekf.bc_0p0.Out;
    x2cModel.blocks.sest.sekf.bP12_k.Switch =
        &x2cModel.blocks.sest.sekf.bfirst.Out;
    x2cModel.blocks.sest.sekf.bP12_k.In3 =
        &x2cModel.blocks.sest.sekf.bP12_z.Out;

    /* Block P12_z                                                                                                    */
    x2cModel.blocks.sest.sekf.bP12_z.In =
        &x2cModel.blocks.sest.sekf.smeas.sz.bSub22.Out;

    /* Block P22_k                                                                                                    */
    x2cModel.blocks.sest.sekf.bP22_k.In1 =
        &x2cModel.blocks.sest.sekf.bc_0p030461741978670857.Out;
    x2cModel.blocks.sest.sekf.bP22_k.Switch =
        &x2cModel.blocks.sest.sekf.bfirst.Out;
    x2cModel.blocks.sest.sekf.bP22_k.In3 =
        &x2cModel.blocks.sest.sekf.bP22_z.Out;

    /* Block P22_z                                                                                                    */
    x2cModel.blocks.sest.sekf.bP22_z.In =
        &x2cModel.blocks.sest.sekf.smeas.sz.bSub23.Out;

    /* Block Saturation1                                                                                              */
    x2cModel.blocks.sest.sekf.bSaturation1.In =
        &x2cModel.blocks.sest.sekf.bGain2.Out;

    /* Block c_0p0                                                                                                    */

    /* Block c_0p030461741978670857                                                                                   */

    /* Block c_1p0                                                                                                    */

    /* Block first                                                                                                    */
    x2cModel.blocks.sest.sekf.bfirst.Plus =
        &x2cModel.blocks.sest.sekf.bc_1p0.Out;
    x2cModel.blocks.sest.sekf.bfirst.Minus =
        &x2cModel.blocks.sest.sekf.bstarted.Out;

    /* Block Add17                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bAdd17.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult21.Out;
    x2cModel.blocks.sest.sekf.smeas.bAdd17.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bc_9p81.Out;

    /* Block Add18                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bAdd18.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult21.Out;
    x2cModel.blocks.sest.sekf.smeas.bAdd18.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bc_9p81.Out;

    /* Block Add19                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bAdd19.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bSub6.Out;
    x2cModel.blocks.sest.sekf.smeas.bAdd19.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bGain14.Out;

    /* Block Add20                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.bAdd20.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult21.Out;
    x2cModel.blocks.sest.sekf.smeas.bAdd20.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bGain16.Out;

    /* Block Cos3                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.bCos3.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd15.Out;

    /* Block Cos4                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.bCos4.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd16.Out;

    /* Block Gain11                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bGain11.In =
        &x2cModel.blocks.sest.sekf.smeas.bMult27.Out;

    /* Block Gain12                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bGain12.In =
        &x2cModel.blocks.sest.sekf.smeas.bMult29.Out;

    /* Block Gain13                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bGain13.In =
        &x2cModel.blocks.sest.sekf.smeas.bMult31.Out;

    /* Block Gain14                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bGain14.In =
        &x2cModel.blocks.sest.sekf.smeas.bMult34.Out;

    /* Block Gain15                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bGain15.In =
        &x2cModel.blocks.sest.sekf.smeas.bMult35.Out;

    /* Block Gain16                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bGain16.In =
        &x2cModel.blocks.sest.sekf.smeas.bCos3.Out;

    /* Block Mult21                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult21.In1 =
        &x2cModel.blocks.sest.bq.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult21.In2 =
        &x2cModel.blocks.sest.bVa.Out;

    /* Block Mult22                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult22.In1 =
        &x2cModel.blocks.sest.bp.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult22.In2 =
        &x2cModel.blocks.sest.bVa.Out;

    /* Block Mult23                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult23.In1 =
        &x2cModel.blocks.sest.br.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult23.In2 =
        &x2cModel.blocks.sest.bVa.Out;

    /* Block Mult24                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult24.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bAdd17.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult24.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bSin4.Out;

    /* Block Mult25                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult25.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult23.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult25.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bCos4.Out;

    /* Block Mult26                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult26.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult22.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult26.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bSin4.Out;

    /* Block Mult27                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult27.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bSin3.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult27.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bCos4.Out;

    /* Block Mult28                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult28.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult21.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult28.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bCos4.Out;

    /* Block Mult29                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult29.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bCos3.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult29.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bCos4.Out;

    /* Block Mult30                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult30.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bAdd18.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult30.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bCos4.Out;

    /* Block Mult31                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult31.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bCos3.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult31.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bCos4.Out;

    /* Block Mult32                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult32.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult23.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult32.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bSin4.Out;

    /* Block Mult33                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult33.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult22.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult33.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bCos4.Out;

    /* Block Mult34                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult34.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bSin3.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult34.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bSin4.Out;

    /* Block Mult35                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult35.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bSin3.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult35.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bCos4.Out;

    /* Block Mult36                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.bMult36.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bAdd20.Out;
    x2cModel.blocks.sest.sekf.smeas.bMult36.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bSin4.Out;

    /* Block Negation4                                                                                                */
    x2cModel.blocks.sest.sekf.smeas.bNegation4.In =
        &x2cModel.blocks.sest.sekf.smeas.bMult28.Out;

    /* Block Negation5                                                                                                */
    x2cModel.blocks.sest.sekf.smeas.bNegation5.In =
        &x2cModel.blocks.sest.sekf.smeas.bGain13.Out;

    /* Block Negation6                                                                                                */
    x2cModel.blocks.sest.sekf.smeas.bNegation6.In =
        &x2cModel.blocks.sest.sekf.smeas.bMult32.Out;

    /* Block Sin3                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.bSin3.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd15.Out;

    /* Block Sin4                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.bSin4.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd16.Out;

    /* Block Sub3                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.bSub3.Plus =
        &x2cModel.blocks.sest.sekf.smeas.bMult25.Out;
    x2cModel.blocks.sest.sekf.smeas.bSub3.Minus =
        &x2cModel.blocks.sest.sekf.smeas.bMult26.Out;

    /* Block Sub4                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.bSub4.Plus =
        &x2cModel.blocks.sest.sekf.smeas.bSub3.Out;
    x2cModel.blocks.sest.sekf.smeas.bSub4.Minus =
        &x2cModel.blocks.sest.sekf.smeas.bGain11.Out;

    /* Block Sub5                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.bSub5.Plus =
        &x2cModel.blocks.sest.sekf.smeas.bNegation4.Out;
    x2cModel.blocks.sest.sekf.smeas.bSub5.Minus =
        &x2cModel.blocks.sest.sekf.smeas.bGain12.Out;

    /* Block Sub6                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.bSub6.Plus =
        &x2cModel.blocks.sest.sekf.smeas.bNegation6.Out;
    x2cModel.blocks.sest.sekf.smeas.bSub6.Minus =
        &x2cModel.blocks.sest.sekf.smeas.bMult33.Out;

    /* Block c_0p0                                                                                                    */

    /* Block c_9p81                                                                                                   */

    /* Block phi                                                                                                      */
    x2cModel.blocks.sest.sekf.smeas.bphi.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd39.Out;
    x2cModel.blocks.sest.sekf.smeas.bphi.Minus =
        &x2cModel.blocks.sest.sekf.smeas.bc_0p0.Out;

    /* Block theta                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.btheta.In =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd40.Out;

    /* Block Add21                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sx.bAdd21.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult24.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bAdd21.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult37.Out;

    /* Block Add22                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sx.bAdd22.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult40.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bAdd22.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bc_0p5.Out;

    /* Block Add23                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sx.bAdd23.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bAdd15.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bAdd23.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult42.Out;

    /* Block Add24                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sx.bAdd24.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bAdd16.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bAdd24.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult43.Out;

    /* Block Div3                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sx.bDiv3.Num =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult38.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bDiv3.Den =
        &x2cModel.blocks.sest.sekf.smeas.sx.bAdd22.Out;

    /* Block Div4                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sx.bDiv4.Num =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult39.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bDiv4.Den =
        &x2cModel.blocks.sest.sekf.smeas.sx.bAdd22.Out;

    /* Block Div5                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sx.bDiv5.Num =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult41.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bDiv5.Den =
        &x2cModel.blocks.sest.sekf.smeas.sx.bAdd22.Out;

    /* Block K1                                                                                                       */
    x2cModel.blocks.sest.sekf.smeas.sx.bK1.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bDiv3.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bK1.Switch =
        &x2cModel.blocks.sest.sekf.smeas.sx.bgate.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bK1.In3 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bc_0p0.Out;

    /* Block K2                                                                                                       */
    x2cModel.blocks.sest.sekf.smeas.sx.bK2.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bDiv4.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bK2.Switch =
        &x2cModel.blocks.sest.sekf.smeas.sx.bgate.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bK2.In3 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bc_0p0.Out;

    /* Block Mult37                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult37.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult30.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult37.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub7.Out;

    /* Block Mult38                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult38.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bAdd12.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult38.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bMult30.Out;

    /* Block Mult39                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult39.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bAdd14.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult39.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bMult30.Out;

    /* Block Mult40                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult40.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult39.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult40.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bMult30.Out;

    /* Block Mult41                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult41.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub8.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult41.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub8.Out;

    /* Block Mult42                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult42.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bK1.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult42.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub8.Out;

    /* Block Mult43                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult43.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bK2.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult43.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub8.Out;

    /* Block Mult44                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult44.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bK1.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult44.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult38.Out;

    /* Block Mult45                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult45.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bK1.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult45.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult39.Out;

    /* Block Mult46                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sx.bMult46.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bK2.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bMult46.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult39.Out;

    /* Block Sub10                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sx.bSub10.Plus =
        &x2cModel.blocks.sest.sekf.sprop.bAdd12.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bSub10.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult45.Out;

    /* Block Sub11                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sx.bSub11.Plus =
        &x2cModel.blocks.sest.sekf.sprop.bAdd14.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bSub11.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult46.Out;

    /* Block Sub7                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sx.bSub7.Plus =
        &x2cModel.blocks.sest.sekf.sprop.bAdd16.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bSub7.Minus =
        &x2cModel.blocks.sest.sekf.sprop.bAdd16.Out;

    /* Block Sub8                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sx.bSub8.Plus =
        &x2cModel.inports.baccel_x;
    x2cModel.blocks.sest.sekf.smeas.sx.bSub8.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bAdd21.Out;

    /* Block Sub9                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sx.bSub9.Plus =
        &x2cModel.blocks.sest.sekf.sprop.bAdd9.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bSub9.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bMult44.Out;

    /* Block c_0p0                                                                                                    */

    /* Block c_0p5                                                                                                    */

    /* Block c_3p84                                                                                                   */

    /* Block gate                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sx.bgate.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bc_3p84.Out;
    x2cModel.blocks.sest.sekf.smeas.sx.bgate.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bDiv5.Out;

    /* Block Add25                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd25.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bSub4.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd25.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult47.Out;

    /* Block Add26                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd26.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd25.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd26.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult48.Out;

    /* Block Add27                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd27.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult49.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd27.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult50.Out;

    /* Block Add28                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd28.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult51.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd28.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult52.Out;

    /* Block Add29                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd29.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult53.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd29.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult54.Out;

    /* Block Add30                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd30.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd29.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd30.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bc_8p0.Out;

    /* Block Add31                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd31.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bAdd23.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd31.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult56.Out;

    /* Block Add32                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd32.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bAdd24.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bAdd32.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult57.Out;

    /* Block Div6                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sy.bDiv6.Num =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd27.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bDiv6.Den =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd30.Out;

    /* Block Div7                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sy.bDiv7.Num =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd28.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bDiv7.Den =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd30.Out;

    /* Block Div8                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sy.bDiv8.Num =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult55.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bDiv8.Den =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd30.Out;

    /* Block K1                                                                                                       */
    x2cModel.blocks.sest.sekf.smeas.sy.bK1.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bDiv6.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bK1.Switch =
        &x2cModel.blocks.sest.sekf.smeas.sy.bgate.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bK1.In3 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bc_0p0.Out;

    /* Block K2                                                                                                       */
    x2cModel.blocks.sest.sekf.smeas.sy.bK2.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bDiv7.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bK2.Switch =
        &x2cModel.blocks.sest.sekf.smeas.sy.bgate.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bK2.In3 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bc_0p0.Out;

    /* Block Mult47                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult47.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bNegation5.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult47.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub12.Out;

    /* Block Mult48                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult48.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bAdd19.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult48.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub13.Out;

    /* Block Mult49                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult49.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub9.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult49.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bNegation5.Out;

    /* Block Mult50                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult50.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub10.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult50.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bAdd19.Out;

    /* Block Mult51                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult51.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub10.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult51.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bNegation5.Out;

    /* Block Mult52                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult52.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub11.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult52.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bAdd19.Out;

    /* Block Mult53                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult53.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd27.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult53.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bNegation5.Out;

    /* Block Mult54                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult54.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd28.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult54.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bAdd19.Out;

    /* Block Mult55                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult55.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub14.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult55.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub14.Out;

    /* Block Mult56                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult56.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bK1.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult56.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub14.Out;

    /* Block Mult57                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult57.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bK2.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult57.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub14.Out;

    /* Block Mult58                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult58.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bK1.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult58.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd27.Out;

    /* Block Mult59                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult59.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bK1.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult59.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd28.Out;

    /* Block Mult60                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sy.bMult60.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bK2.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bMult60.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd28.Out;

    /* Block Sub12                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bSub12.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bAdd23.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bSub12.Minus =
        &x2cModel.blocks.sest.sekf.sprop.bAdd15.Out;

    /* Block Sub13                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bSub13.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bAdd24.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bSub13.Minus =
        &x2cModel.blocks.sest.sekf.sprop.bAdd16.Out;

    /* Block Sub14                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bSub14.Plus =
        &x2cModel.inports.baccel_y;
    x2cModel.blocks.sest.sekf.smeas.sy.bSub14.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd26.Out;

    /* Block Sub15                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bSub15.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub9.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bSub15.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult58.Out;

    /* Block Sub16                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bSub16.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub10.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bSub16.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult59.Out;

    /* Block Sub17                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sy.bSub17.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sx.bSub11.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bSub17.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bMult60.Out;

    /* Block c_0p0                                                                                                    */

    /* Block c_3p84                                                                                                   */

    /* Block c_8p0                                                                                                    */

    /* Block gate                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sy.bgate.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bc_3p84.Out;
    x2cModel.blocks.sest.sekf.smeas.sy.bgate.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bDiv8.Out;

    /* Block Add33                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd33.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bSub5.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd33.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult61.Out;

    /* Block Add34                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd34.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd33.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd34.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult62.Out;

    /* Block Add35                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd35.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult63.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd35.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult64.Out;

    /* Block Add36                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd36.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult65.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd36.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult66.Out;

    /* Block Add37                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd37.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult67.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd37.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult68.Out;

    /* Block Add38                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd38.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd37.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd38.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bc_0p5.Out;

    /* Block Add39                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd39.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd31.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd39.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult70.Out;

    /* Block Add40                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd40.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd32.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bAdd40.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult71.Out;

    /* Block Div10                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bDiv10.Num =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd36.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bDiv10.Den =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd38.Out;

    /* Block Div11                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bDiv11.Num =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult69.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bDiv11.Den =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd38.Out;

    /* Block Div9                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sz.bDiv9.Num =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd35.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bDiv9.Den =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd38.Out;

    /* Block K1                                                                                                       */
    x2cModel.blocks.sest.sekf.smeas.sz.bK1.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bDiv9.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bK1.Switch =
        &x2cModel.blocks.sest.sekf.smeas.sz.bgate.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bK1.In3 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bc_0p0.Out;

    /* Block K2                                                                                                       */
    x2cModel.blocks.sest.sekf.smeas.sz.bK2.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bDiv10.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bK2.Switch =
        &x2cModel.blocks.sest.sekf.smeas.sz.bgate.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bK2.In3 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bc_0p0.Out;

    /* Block Mult61                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult61.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bGain15.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult61.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bSub18.Out;

    /* Block Mult62                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult62.In1 =
        &x2cModel.blocks.sest.sekf.smeas.bMult36.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult62.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bSub19.Out;

    /* Block Mult63                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult63.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub15.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult63.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bGain15.Out;

    /* Block Mult64                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult64.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub16.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult64.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bMult36.Out;

    /* Block Mult65                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult65.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub16.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult65.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bGain15.Out;

    /* Block Mult66                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult66.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub17.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult66.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bMult36.Out;

    /* Block Mult67                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult67.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd35.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult67.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bGain15.Out;

    /* Block Mult68                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult68.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd36.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult68.In2 =
        &x2cModel.blocks.sest.sekf.smeas.bMult36.Out;

    /* Block Mult69                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult69.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bSub20.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult69.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bSub20.Out;

    /* Block Mult70                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult70.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bK1.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult70.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bSub20.Out;

    /* Block Mult71                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult71.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bK2.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult71.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bSub20.Out;

    /* Block Mult72                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult72.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bK1.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult72.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd35.Out;

    /* Block Mult73                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult73.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bK1.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult73.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd36.Out;

    /* Block Mult74                                                                                                   */
    x2cModel.blocks.sest.sekf.smeas.sz.bMult74.In1 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bK2.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bMult74.In2 =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd36.Out;

    /* Block Sub18                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bSub18.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd31.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bSub18.Minus =
        &x2cModel.blocks.sest.sekf.sprop.bAdd15.Out;

    /* Block Sub19                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bSub19.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bAdd32.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bSub19.Minus =
        &x2cModel.blocks.sest.sekf.sprop.bAdd16.Out;

    /* Block Sub20                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bSub20.Plus =
        &x2cModel.inports.baccel_z;
    x2cModel.blocks.sest.sekf.smeas.sz.bSub20.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sz.bAdd34.Out;

    /* Block Sub21                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bSub21.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub15.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bSub21.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult72.Out;

    /* Block Sub22                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bSub22.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub16.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bSub22.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult73.Out;

    /* Block Sub23                                                                                                    */
    x2cModel.blocks.sest.sekf.smeas.sz.bSub23.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sy.bSub17.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bSub23.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sz.bMult74.Out;

    /* Block c_0p0                                                                                                    */

    /* Block c_0p5                                                                                                    */

    /* Block c_3p84                                                                                                   */

    /* Block gate                                                                                                     */
    x2cModel.blocks.sest.sekf.smeas.sz.bgate.Plus =
        &x2cModel.blocks.sest.sekf.smeas.sz.bc_3p84.Out;
    x2cModel.blocks.sest.sekf.smeas.sz.bgate.Minus =
        &x2cModel.blocks.sest.sekf.smeas.sz.bDiv11.Out;

    /* Block one                                                                                                      */
    x2cModel.blocks.sest.sekf.bone.In =
        &x2cModel.blocks.sest.sekf.bc_1p0.Out;

    /* Block phi_acc0                                                                                                 */
    x2cModel.blocks.sest.sekf.bphi_acc0.y =
        &x2cModel.blocks.sest.sekf.bNegation1.Out;
    x2cModel.blocks.sest.sekf.bphi_acc0.x =
        &x2cModel.blocks.sest.sekf.bNegation2.Out;

    /* Block phi_k                                                                                                    */
    x2cModel.blocks.sest.sekf.bphi_k.In1 =
        &x2cModel.blocks.sest.sekf.bphi_acc0.Out;
    x2cModel.blocks.sest.sekf.bphi_k.Switch =
        &x2cModel.blocks.sest.sekf.bfirst.Out;
    x2cModel.blocks.sest.sekf.bphi_k.In3 =
        &x2cModel.blocks.sest.sekf.bphi_z.Out;

    /* Block phi_z                                                                                                    */
    x2cModel.blocks.sest.sekf.bphi_z.In =
        &x2cModel.blocks.sest.sekf.smeas.bphi.Out;

    /* Block Add1                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bAdd1.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bMult1.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd1.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bMult2.Out;

    /* Block Add10                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bAdd10.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bMult17.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd10.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bMult18.Out;

    /* Block Add11                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bAdd11.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bAdd10.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd11.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bMult19.Out;

    /* Block Add12                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bAdd12.In1 =
        &x2cModel.blocks.sest.sekf.bP12_k.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd12.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bGain6.Out;

    /* Block Add13                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bAdd13.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bGain7.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd13.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bc_6p148034394395376em06.Out;

    /* Block Add14                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bAdd14.In1 =
        &x2cModel.blocks.sest.sekf.bP22_k.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd14.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bGain8.Out;

    /* Block Add15                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bAdd15.In1 =
        &x2cModel.blocks.sest.sekf.bphi_k.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd15.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bGain9.Out;

    /* Block Add16                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bAdd16.In1 =
        &x2cModel.blocks.sest.sekf.btheta_k.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd16.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bGain10.Out;

    /* Block Add2                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bAdd2.In1 =
        &x2cModel.blocks.sest.bp.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd2.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bMult3.Out;

    /* Block Add3                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bAdd3.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bMult9.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd3.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bMult10.Out;

    /* Block Add4                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bAdd4.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bMult12.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd4.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bMult13.Out;

    /* Block Add5                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bAdd5.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bMult14.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd5.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bMult15.Out;

    /* Block Add6                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bAdd6.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bMult16.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd6.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bc_1p0.Out;

    /* Block Add7                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bAdd7.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bGain3.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd7.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bGain4.Out;

    /* Block Add8                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bAdd8.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bAdd7.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd8.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bc_1em06.Out;

    /* Block Add9                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bAdd9.In1 =
        &x2cModel.blocks.sest.sekf.bP11_k.Out;
    x2cModel.blocks.sest.sekf.sprop.bAdd9.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bGain5.Out;

    /* Block Cos1                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bCos1.In =
        &x2cModel.blocks.sest.sekf.bphi_k.Out;

    /* Block Cos2                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bCos2.In =
        &x2cModel.blocks.sest.sekf.btheta_k.Out;

    /* Block Div1                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bDiv1.Num =
        &x2cModel.blocks.sest.sekf.sprop.bSin2.Out;
    x2cModel.blocks.sest.sekf.sprop.bDiv1.Den =
        &x2cModel.blocks.sest.sekf.sprop.bCos2.Out;

    /* Block Div2                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bDiv2.Num =
        &x2cModel.blocks.sest.sekf.sprop.bAdd3.Out;
    x2cModel.blocks.sest.sekf.sprop.bDiv2.Den =
        &x2cModel.blocks.sest.sekf.sprop.bMult11.Out;

    /* Block Gain10                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bGain10.In =
        &x2cModel.blocks.sest.sekf.sprop.bSub1.Out;

    /* Block Gain3                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain3.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd5.Out;

    /* Block Gain4                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain4.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd6.Out;

    /* Block Gain5                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain5.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd8.Out;

    /* Block Gain6                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain6.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd11.Out;

    /* Block Gain7                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain7.In =
        &x2cModel.blocks.sest.sekf.sprop.bMult20.Out;

    /* Block Gain8                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain8.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd13.Out;

    /* Block Gain9                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bGain9.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd2.Out;

    /* Block Mult1                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bMult1.In1 =
        &x2cModel.blocks.sest.bq.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult1.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bSin1.Out;

    /* Block Mult10                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult10.In1 =
        &x2cModel.blocks.sest.br.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult10.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bCos1.Out;

    /* Block Mult11                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult11.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bCos2.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult11.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bCos2.Out;

    /* Block Mult12                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult12.In1 =
        &x2cModel.blocks.sest.bq.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult12.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bSin1.Out;

    /* Block Mult13                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult13.In1 =
        &x2cModel.blocks.sest.br.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult13.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bCos1.Out;

    /* Block Mult14                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult14.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bMult8.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult14.In2 =
        &x2cModel.blocks.sest.sekf.bP11_k.Out;

    /* Block Mult15                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult15.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bDiv2.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult15.In2 =
        &x2cModel.blocks.sest.sekf.bP12_k.Out;

    /* Block Mult16                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult16.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bDiv1.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult16.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bDiv1.Out;

    /* Block Mult17                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult17.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bMult8.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult17.In2 =
        &x2cModel.blocks.sest.sekf.bP12_k.Out;

    /* Block Mult18                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult18.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bDiv2.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult18.In2 =
        &x2cModel.blocks.sest.sekf.bP22_k.Out;

    /* Block Mult19                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult19.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bNegation3.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult19.In2 =
        &x2cModel.blocks.sest.sekf.bP11_k.Out;

    /* Block Mult2                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bMult2.In1 =
        &x2cModel.blocks.sest.br.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult2.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bCos1.Out;

    /* Block Mult20                                                                                                   */
    x2cModel.blocks.sest.sekf.sprop.bMult20.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bNegation3.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult20.In2 =
        &x2cModel.blocks.sest.sekf.bP12_k.Out;

    /* Block Mult3                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bMult3.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bAdd1.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult3.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bDiv1.Out;

    /* Block Mult4                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bMult4.In1 =
        &x2cModel.blocks.sest.bq.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult4.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bCos1.Out;

    /* Block Mult5                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bMult5.In1 =
        &x2cModel.blocks.sest.br.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult5.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bSin1.Out;

    /* Block Mult6                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bMult6.In1 =
        &x2cModel.blocks.sest.bq.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult6.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bCos1.Out;

    /* Block Mult7                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bMult7.In1 =
        &x2cModel.blocks.sest.br.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult7.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bSin1.Out;

    /* Block Mult8                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bMult8.In1 =
        &x2cModel.blocks.sest.sekf.sprop.bSub2.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult8.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bDiv1.Out;

    /* Block Mult9                                                                                                    */
    x2cModel.blocks.sest.sekf.sprop.bMult9.In1 =
        &x2cModel.blocks.sest.bq.Out;
    x2cModel.blocks.sest.sekf.sprop.bMult9.In2 =
        &x2cModel.blocks.sest.sekf.sprop.bSin1.Out;

    /* Block Negation3                                                                                                */
    x2cModel.blocks.sest.sekf.sprop.bNegation3.In =
        &x2cModel.blocks.sest.sekf.sprop.bAdd4.Out;

    /* Block Sin1                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bSin1.In =
        &x2cModel.blocks.sest.sekf.bphi_k.Out;

    /* Block Sin2                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bSin2.In =
        &x2cModel.blocks.sest.sekf.btheta_k.Out;

    /* Block Sub1                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bSub1.Plus =
        &x2cModel.blocks.sest.sekf.sprop.bMult4.Out;
    x2cModel.blocks.sest.sekf.sprop.bSub1.Minus =
        &x2cModel.blocks.sest.sekf.sprop.bMult5.Out;

    /* Block Sub2                                                                                                     */
    x2cModel.blocks.sest.sekf.sprop.bSub2.Plus =
        &x2cModel.blocks.sest.sekf.sprop.bMult6.Out;
    x2cModel.blocks.sest.sekf.sprop.bSub2.Minus =
        &x2cModel.blocks.sest.sekf.sprop.bMult7.Out;

    /* Block c_1em06                                                                                                  */

    /* Block c_1p0                                                                                                    */

    /* Block c_6p148034394395376em06                                                                                  */

    /* Block started                                                                                                  */
    x2cModel.blocks.sest.sekf.bstarted.In =
        &x2cModel.blocks.sest.sekf.bone.Out;

    /* Block theta_acc0                                                                                               */
    x2cModel.blocks.sest.sekf.btheta_acc0.In =
        &x2cModel.blocks.sest.sekf.bSaturation1.Out;

    /* Block theta_k                                                                                                  */
    x2cModel.blocks.sest.sekf.btheta_k.In1 =
        &x2cModel.blocks.sest.sekf.btheta_acc0.Out;
    x2cModel.blocks.sest.sekf.btheta_k.Switch =
        &x2cModel.blocks.sest.sekf.bfirst.Out;
    x2cModel.blocks.sest.sekf.btheta_k.In3 =
        &x2cModel.blocks.sest.sekf.btheta_z.Out;

    /* Block theta_z                                                                                                  */
    x2cModel.blocks.sest.sekf.btheta_z.In =
        &x2cModel.blocks.sest.sekf.smeas.btheta.Out;

    /* Block first                                                                                                    */
    x2cModel.blocks.sest.bfirst.Plus =
        &x2cModel.blocks.sest.bc_1p0.Out;
    x2cModel.blocks.sest.bfirst.Minus =
        &x2cModel.blocks.sest.bstarted.Out;

    /* Block Abs1                                                                                                     */
    x2cModel.blocks.sest.sgps.bAbs1.In =
        &x2cModel.blocks.sest.sgps.bSub24.Out;

    /* Block Abs2                                                                                                     */
    x2cModel.blocks.sest.sgps.bAbs2.In =
        &x2cModel.blocks.sest.sgps.bSub25.Out;

    /* Block Abs3                                                                                                     */
    x2cModel.blocks.sest.sgps.bAbs3.In =
        &x2cModel.blocks.sest.sgps.bSub26.Out;

    /* Block Add41                                                                                                    */
    x2cModel.blocks.sest.sgps.bAdd41.In1 =
        &x2cModel.blocks.sest.sgps.bAbs1.Out;
    x2cModel.blocks.sest.sgps.bAdd41.In2 =
        &x2cModel.blocks.sest.sgps.bAbs2.Out;

    /* Block Add42                                                                                                    */
    x2cModel.blocks.sest.sgps.bAdd42.In1 =
        &x2cModel.blocks.sest.sgps.bAdd41.Out;
    x2cModel.blocks.sest.sgps.bAdd42.In2 =
        &x2cModel.blocks.sest.sgps.bAbs3.Out;

    /* Block Add43                                                                                                    */
    x2cModel.blocks.sest.sgps.bAdd43.In1 =
        &x2cModel.blocks.sest.sgps.bpn_z.Out;
    x2cModel.blocks.sest.sgps.bAdd43.In2 =
        &x2cModel.blocks.sest.sgps.bGain19.Out;

    /* Block Add44                                                                                                    */
    x2cModel.blocks.sest.sgps.bAdd44.In1 =
        &x2cModel.blocks.sest.sgps.bpe_z.Out;
    x2cModel.blocks.sest.sgps.bAdd44.In2 =
        &x2cModel.blocks.sest.sgps.bGain20.Out;

    /* Block Add45                                                                                                    */
    x2cModel.blocks.sest.sgps.bAdd45.In1 =
        &x2cModel.blocks.sest.sgps.bAdd43.Out;
    x2cModel.blocks.sest.sgps.bAdd45.In2 =
        &x2cModel.blocks.sest.sgps.bGain22.Out;

    /* Block Add46                                                                                                    */
    x2cModel.blocks.sest.sgps.bAdd46.In1 =
        &x2cModel.blocks.sest.sgps.bAdd44.Out;
    x2cModel.blocks.sest.sgps.bAdd46.In2 =
        &x2cModel.blocks.sest.sgps.bGain23.Out;

    /* Block AutoSwitch1                                                                                              */
    x2cModel.blocks.sest.sgps.bAutoSwitch1.In1 =
        &x2cModel.blocks.sest.sgps.bchi_corr.Out;
    x2cModel.blocks.sest.sgps.bAutoSwitch1.Switch =
        &x2cModel.blocks.sest.sgps.bnew_fix.Out;
    x2cModel.blocks.sest.sgps.bAutoSwitch1.In3 =
        &x2cModel.blocks.sest.sgps.bchi_pred.Out;

    /* Block AutoSwitch2                                                                                              */
    x2cModel.blocks.sest.sgps.bAutoSwitch2.In1 =
        &x2cModel.blocks.sest.sgps.bAdd45.Out;
    x2cModel.blocks.sest.sgps.bAutoSwitch2.Switch =
        &x2cModel.blocks.sest.sgps.bnew_fix.Out;
    x2cModel.blocks.sest.sgps.bAutoSwitch2.In3 =
        &x2cModel.blocks.sest.sgps.bAdd43.Out;

    /* Block AutoSwitch3                                                                                              */
    x2cModel.blocks.sest.sgps.bAutoSwitch3.In1 =
        &x2cModel.blocks.sest.sgps.bAdd46.Out;
    x2cModel.blocks.sest.sgps.bAutoSwitch3.Switch =
        &x2cModel.blocks.sest.sgps.bnew_fix.Out;
    x2cModel.blocks.sest.sgps.bAutoSwitch3.In3 =
        &x2cModel.blocks.sest.sgps.bAdd44.Out;

    /* Block Cos5                                                                                                     */
    x2cModel.blocks.sest.sgps.bCos5.In =
        &x2cModel.blocks.sest.sekf.smeas.bphi.Out;

    /* Block Cos6                                                                                                     */
    x2cModel.blocks.sest.sgps.bCos6.In =
        &x2cModel.blocks.sest.sgps.bchi_z.Out;

    /* Block Div12                                                                                                    */
    x2cModel.blocks.sest.sgps.bDiv12.Num =
        &x2cModel.blocks.sest.sgps.bSin5.Out;
    x2cModel.blocks.sest.sgps.bDiv12.Den =
        &x2cModel.blocks.sest.sgps.bCos5.Out;

    /* Block Div13                                                                                                    */
    x2cModel.blocks.sest.sgps.bDiv13.Num =
        &x2cModel.blocks.sest.sgps.bDiv12.Out;
    x2cModel.blocks.sest.sgps.bDiv13.Den =
        &x2cModel.blocks.sest.sgps.bVg_safe.Out;

    /* Block Gain17                                                                                                   */
    x2cModel.blocks.sest.sgps.bGain17.In =
        &x2cModel.blocks.sest.sgps.bDiv13.Out;

    /* Block Gain18                                                                                                   */
    x2cModel.blocks.sest.sgps.bGain18.In =
        &x2cModel.blocks.sest.sgps.bGain17.Out;

    /* Block Gain19                                                                                                   */
    x2cModel.blocks.sest.sgps.bGain19.In =
        &x2cModel.blocks.sest.sgps.bMult75.Out;

    /* Block Gain20                                                                                                   */
    x2cModel.blocks.sest.sgps.bGain20.In =
        &x2cModel.blocks.sest.sgps.bMult76.Out;

    /* Block Gain21                                                                                                   */
    x2cModel.blocks.sest.sgps.bGain21.In =
        &x2cModel.blocks.sest.sgps.buSub1.Out;

    /* Block Gain22                                                                                                   */
    x2cModel.blocks.sest.sgps.bGain22.In =
        &x2cModel.blocks.sest.sgps.bSub27.Out;

    /* Block Gain23                                                                                                   */
    x2cModel.blocks.sest.sgps.bGain23.In =
        &x2cModel.blocks.sest.sgps.bSub28.Out;

    /* Block Mult75                                                                                                   */
    x2cModel.blocks.sest.sgps.bMult75.In1 =
        &x2cModel.blocks.sest.bVg.Out;
    x2cModel.blocks.sest.sgps.bMult75.In2 =
        &x2cModel.blocks.sest.sgps.bCos6.Out;

    /* Block Mult76                                                                                                   */
    x2cModel.blocks.sest.sgps.bMult76.In1 =
        &x2cModel.blocks.sest.bVg.Out;
    x2cModel.blocks.sest.sgps.bMult76.In2 =
        &x2cModel.blocks.sest.sgps.bSin6.Out;

    /* Block Sin5                                                                                                     */
    x2cModel.blocks.sest.sgps.bSin5.In =
        &x2cModel.blocks.sest.sekf.smeas.bphi.Out;

    /* Block Sin6                                                                                                     */
    x2cModel.blocks.sest.sgps.bSin6.In =
        &x2cModel.blocks.sest.sgps.bchi_z.Out;

    /* Block Sub24                                                                                                    */
    x2cModel.blocks.sest.sgps.bSub24.Plus =
        &x2cModel.inports.bgps_n;
    x2cModel.blocks.sest.sgps.bSub24.Minus =
        &x2cModel.blocks.sest.sgps.bgps_n_z.Out;

    /* Block Sub25                                                                                                    */
    x2cModel.blocks.sest.sgps.bSub25.Plus =
        &x2cModel.inports.bgps_e;
    x2cModel.blocks.sest.sgps.bSub25.Minus =
        &x2cModel.blocks.sest.sgps.bgps_e_z.Out;

    /* Block Sub26                                                                                                    */
    x2cModel.blocks.sest.sgps.bSub26.Plus =
        &x2cModel.inports.bgps_course;
    x2cModel.blocks.sest.sgps.bSub26.Minus =
        &x2cModel.blocks.sest.sgps.bgps_chi_z.Out;

    /* Block Sub27                                                                                                    */
    x2cModel.blocks.sest.sgps.bSub27.Plus =
        &x2cModel.inports.bgps_n;
    x2cModel.blocks.sest.sgps.bSub27.Minus =
        &x2cModel.blocks.sest.sgps.bAdd43.Out;

    /* Block Sub28                                                                                                    */
    x2cModel.blocks.sest.sgps.bSub28.Plus =
        &x2cModel.inports.bgps_e;
    x2cModel.blocks.sest.sgps.bSub28.Minus =
        &x2cModel.blocks.sest.sgps.bAdd44.Out;

    /* Block Vg_safe                                                                                                  */
    x2cModel.blocks.sest.sgps.bVg_safe.In1 =
        &x2cModel.blocks.sest.bVg.Out;
    x2cModel.blocks.sest.sgps.bVg_safe.In2 =
        &x2cModel.blocks.sest.sgps.bc_5p0.Out;

    /* Block c_0p0                                                                                                    */

    /* Block c_1p0                                                                                                    */

    /* Block c_5p0                                                                                                    */

    /* Block chi                                                                                                      */
    x2cModel.blocks.sest.sgps.bchi.In1 =
        &x2cModel.blocks.sest.sgps.buSub2.Out;
    x2cModel.blocks.sest.sgps.bchi.Switch =
        &x2cModel.blocks.sest.sgps.bfirst.Out;
    x2cModel.blocks.sest.sgps.bchi.In3 =
        &x2cModel.blocks.sest.sgps.bAutoSwitch1.Out;

    /* Block chi_corr                                                                                                 */
    x2cModel.blocks.sest.sgps.bchi_corr.In1 =
        &x2cModel.blocks.sest.sgps.bchi_pred.Out;
    x2cModel.blocks.sest.sgps.bchi_corr.In2 =
        &x2cModel.blocks.sest.sgps.bGain21.Out;

    /* Block chi_pred                                                                                                 */
    x2cModel.blocks.sest.sgps.bchi_pred.In1 =
        &x2cModel.blocks.sest.sgps.bchi_z.Out;
    x2cModel.blocks.sest.sgps.bchi_pred.In2 =
        &x2cModel.blocks.sest.sgps.bGain18.Out;

    /* Block chi_z                                                                                                    */
    x2cModel.blocks.sest.sgps.bchi_z.In =
        &x2cModel.blocks.sest.sgps.bchi.Out;

    /* Block first                                                                                                    */
    x2cModel.blocks.sest.sgps.bfirst.Plus =
        &x2cModel.blocks.sest.sgps.bc_1p0.Out;
    x2cModel.blocks.sest.sgps.bfirst.Minus =
        &x2cModel.blocks.sest.sgps.bstarted.Out;

    /* Block gps_chi_z                                                                                                */
    x2cModel.blocks.sest.sgps.bgps_chi_z.In =
        &x2cModel.blocks.sest.sgps.bgps_chi_z_in.Out;

    /* Block gps_chi_z_in                                                                                             */
    x2cModel.blocks.sest.sgps.bgps_chi_z_in.In =
        &x2cModel.inports.bgps_course;

    /* Block gps_e_z                                                                                                  */
    x2cModel.blocks.sest.sgps.bgps_e_z.In =
        &x2cModel.blocks.sest.sgps.bgps_e_z_in.Out;

    /* Block gps_e_z_in                                                                                               */
    x2cModel.blocks.sest.sgps.bgps_e_z_in.In =
        &x2cModel.inports.bgps_e;

    /* Block gps_n_z                                                                                                  */
    x2cModel.blocks.sest.sgps.bgps_n_z.In =
        &x2cModel.blocks.sest.sgps.bgps_n_z_in.Out;

    /* Block gps_n_z_in                                                                                               */
    x2cModel.blocks.sest.sgps.bgps_n_z_in.In =
        &x2cModel.inports.bgps_n;

    /* Block new_fix                                                                                                  */
    x2cModel.blocks.sest.sgps.bnew_fix.In1 =
        &x2cModel.blocks.sest.sgps.bc_1p0.Out;
    x2cModel.blocks.sest.sgps.bnew_fix.Switch =
        &x2cModel.blocks.sest.sgps.bAdd42.Out;
    x2cModel.blocks.sest.sgps.bnew_fix.In3 =
        &x2cModel.blocks.sest.sgps.bc_0p0.Out;

    /* Block one                                                                                                      */
    x2cModel.blocks.sest.sgps.bone.In =
        &x2cModel.blocks.sest.sgps.bc_1p0.Out;

    /* Block pe                                                                                                       */
    x2cModel.blocks.sest.sgps.bpe.In1 =
        &x2cModel.inports.bgps_e;
    x2cModel.blocks.sest.sgps.bpe.Switch =
        &x2cModel.blocks.sest.sgps.bfirst.Out;
    x2cModel.blocks.sest.sgps.bpe.In3 =
        &x2cModel.blocks.sest.sgps.bAutoSwitch3.Out;

    /* Block pe_z                                                                                                     */
    x2cModel.blocks.sest.sgps.bpe_z.In =
        &x2cModel.blocks.sest.sgps.bpe.Out;

    /* Block pn                                                                                                       */
    x2cModel.blocks.sest.sgps.bpn.In1 =
        &x2cModel.inports.bgps_n;
    x2cModel.blocks.sest.sgps.bpn.Switch =
        &x2cModel.blocks.sest.sgps.bfirst.Out;
    x2cModel.blocks.sest.sgps.bpn.In3 =
        &x2cModel.blocks.sest.sgps.bAutoSwitch2.Out;

    /* Block pn_z                                                                                                     */
    x2cModel.blocks.sest.sgps.bpn_z.In =
        &x2cModel.blocks.sest.sgps.bpn.Out;

    /* Block started                                                                                                  */
    x2cModel.blocks.sest.sgps.bstarted.In =
        &x2cModel.blocks.sest.sgps.bone.Out;

    /* Block uSub1                                                                                                    */
    x2cModel.blocks.sest.sgps.buSub1.Plus =
        &x2cModel.inports.bgps_course;
    x2cModel.blocks.sest.sgps.buSub1.Minus =
        &x2cModel.blocks.sest.sgps.bchi_pred.Out;

    /* Block uSub2                                                                                                    */
    x2cModel.blocks.sest.sgps.buSub2.Plus =
        &x2cModel.inports.bgps_course;
    x2cModel.blocks.sest.sgps.buSub2.Minus =
        &x2cModel.blocks.sest.sgps.bc_0p0.Out;

    /* Block h                                                                                                        */
    x2cModel.blocks.sest.bh.In =
        &x2cModel.blocks.sest.bps.Out;

    /* Block one                                                                                                      */
    x2cModel.blocks.sest.bone.In =
        &x2cModel.blocks.sest.bc_1p0.Out;

    /* Block p                                                                                                        */
    x2cModel.blocks.sest.bp.In1 =
        &x2cModel.inports.bgyro_x;
    x2cModel.blocks.sest.bp.Switch =
        &x2cModel.blocks.sest.bfirst.Out;
    x2cModel.blocks.sest.bp.In3 =
        &x2cModel.blocks.sest.bp_mix.Out;

    /* Block p_a                                                                                                      */
    x2cModel.blocks.sest.bp_a.In =
        &x2cModel.blocks.sest.bp_z.Out;

    /* Block p_b                                                                                                      */
    x2cModel.blocks.sest.bp_b.In =
        &x2cModel.inports.bgyro_x;

    /* Block p_mix                                                                                                    */
    x2cModel.blocks.sest.bp_mix.In1 =
        &x2cModel.blocks.sest.bp_a.Out;
    x2cModel.blocks.sest.bp_mix.In2 =
        &x2cModel.blocks.sest.bp_b.Out;

    /* Block p_z                                                                                                      */
    x2cModel.blocks.sest.bp_z.In =
        &x2cModel.blocks.sest.bp.Out;

    /* Block pd                                                                                                       */
    x2cModel.blocks.sest.bpd.In1 =
        &x2cModel.inports.bdiff_pres;
    x2cModel.blocks.sest.bpd.Switch =
        &x2cModel.blocks.sest.bfirst.Out;
    x2cModel.blocks.sest.bpd.In3 =
        &x2cModel.blocks.sest.bpd_mix.Out;

    /* Block pd_a                                                                                                     */
    x2cModel.blocks.sest.bpd_a.In =
        &x2cModel.blocks.sest.bpd_z.Out;

    /* Block pd_b                                                                                                     */
    x2cModel.blocks.sest.bpd_b.In =
        &x2cModel.inports.bdiff_pres;

    /* Block pd_mix                                                                                                   */
    x2cModel.blocks.sest.bpd_mix.In1 =
        &x2cModel.blocks.sest.bpd_a.Out;
    x2cModel.blocks.sest.bpd_mix.In2 =
        &x2cModel.blocks.sest.bpd_b.Out;

    /* Block pd_z                                                                                                     */
    x2cModel.blocks.sest.bpd_z.In =
        &x2cModel.blocks.sest.bpd.Out;

    /* Block ps                                                                                                       */
    x2cModel.blocks.sest.bps.In1 =
        &x2cModel.inports.bstatic_pres;
    x2cModel.blocks.sest.bps.Switch =
        &x2cModel.blocks.sest.bfirst.Out;
    x2cModel.blocks.sest.bps.In3 =
        &x2cModel.blocks.sest.bps_mix.Out;

    /* Block ps_a                                                                                                     */
    x2cModel.blocks.sest.bps_a.In =
        &x2cModel.blocks.sest.bps_z.Out;

    /* Block ps_b                                                                                                     */
    x2cModel.blocks.sest.bps_b.In =
        &x2cModel.inports.bstatic_pres;

    /* Block ps_mix                                                                                                   */
    x2cModel.blocks.sest.bps_mix.In1 =
        &x2cModel.blocks.sest.bps_a.Out;
    x2cModel.blocks.sest.bps_mix.In2 =
        &x2cModel.blocks.sest.bps_b.Out;

    /* Block ps_z                                                                                                     */
    x2cModel.blocks.sest.bps_z.In =
        &x2cModel.blocks.sest.bps.Out;

    /* Block q                                                                                                        */
    x2cModel.blocks.sest.bq.In1 =
        &x2cModel.inports.bgyro_y;
    x2cModel.blocks.sest.bq.Switch =
        &x2cModel.blocks.sest.bfirst.Out;
    x2cModel.blocks.sest.bq.In3 =
        &x2cModel.blocks.sest.bq_mix.Out;

    /* Block q_a                                                                                                      */
    x2cModel.blocks.sest.bq_a.In =
        &x2cModel.blocks.sest.bq_z.Out;

    /* Block q_b                                                                                                      */
    x2cModel.blocks.sest.bq_b.In =
        &x2cModel.inports.bgyro_y;

    /* Block q_mix                                                                                                    */
    x2cModel.blocks.sest.bq_mix.In1 =
        &x2cModel.blocks.sest.bq_a.Out;
    x2cModel.blocks.sest.bq_mix.In2 =
        &x2cModel.blocks.sest.bq_b.Out;

    /* Block q_z                                                                                                      */
    x2cModel.blocks.sest.bq_z.In =
        &x2cModel.blocks.sest.bq.Out;

    /* Block r                                                                                                        */
    x2cModel.blocks.sest.br.In1 =
        &x2cModel.inports.bgyro_z;
    x2cModel.blocks.sest.br.Switch =
        &x2cModel.blocks.sest.bfirst.Out;
    x2cModel.blocks.sest.br.In3 =
        &x2cModel.blocks.sest.br_mix.Out;

    /* Block r_a                                                                                                      */
    x2cModel.blocks.sest.br_a.In =
        &x2cModel.blocks.sest.br_z.Out;

    /* Block r_b                                                                                                      */
    x2cModel.blocks.sest.br_b.In =
        &x2cModel.inports.bgyro_z;

    /* Block r_mix                                                                                                    */
    x2cModel.blocks.sest.br_mix.In1 =
        &x2cModel.blocks.sest.br_a.Out;
    x2cModel.blocks.sest.br_mix.In2 =
        &x2cModel.blocks.sest.br_b.Out;

    /* Block r_z                                                                                                      */
    x2cModel.blocks.sest.br_z.In =
        &x2cModel.blocks.sest.br.Out;

    /* Block started                                                                                                  */
    x2cModel.blocks.sest.bstarted.In =
        &x2cModel.blocks.sest.bone.Out;

    /* Block c_0p0                                                                                                    */

    /* Block chi_c                                                                                                    */
    x2cModel.blocks.sguide.bchi_c.In1 =
        &x2cModel.blocks.ssel.bchi.Out;
    x2cModel.blocks.sguide.bchi_c.In2 =
        &x2cModel.blocks.sguide.bchi_err.Out;

    /* Block chi_err                                                                                                  */
    x2cModel.blocks.sguide.bchi_err.In1 =
        &x2cModel.blocks.sguide.bchi_err_path.Out;
    x2cModel.blocks.sguide.bchi_err.Switch =
        &x2cModel.inports.bmode_guide;
    x2cModel.blocks.sguide.bchi_err.In3 =
        &x2cModel.blocks.sguide.buSub6.Out;

    /* Block chi_err_path                                                                                             */
    x2cModel.blocks.sguide.bchi_err_path.In1 =
        &x2cModel.blocks.sguide.sorbit.bchi_err.Out;
    x2cModel.blocks.sguide.bchi_err_path.Switch =
        &x2cModel.inports.bpath_type;
    x2cModel.blocks.sguide.bchi_err_path.In3 =
        &x2cModel.blocks.sguide.buSub5.Out;

    /* Block h_c                                                                                                      */
    x2cModel.blocks.sguide.bh_c.In1 =
        &x2cModel.blocks.sguide.bh_path.Out;
    x2cModel.blocks.sguide.bh_c.Switch =
        &x2cModel.inports.bmode_guide;
    x2cModel.blocks.sguide.bh_c.In3 =
        &x2cModel.inports.bcmd_h;

    /* Block h_path                                                                                                   */
    x2cModel.blocks.sguide.bh_path.In1 =
        &x2cModel.blocks.sguide.sorbit.bNegation9.Out;
    x2cModel.blocks.sguide.bh_path.Switch =
        &x2cModel.inports.bpath_type;
    x2cModel.blocks.sguide.bh_path.In3 =
        &x2cModel.blocks.sguide.sline.bSub35.Out;

    /* Block Add47                                                                                                    */
    x2cModel.blocks.sguide.sline.bAdd47.In1 =
        &x2cModel.blocks.sguide.sline.bMult79.Out;
    x2cModel.blocks.sguide.sline.bAdd47.In2 =
        &x2cModel.blocks.sguide.sline.bMult80.Out;

    /* Block Add48                                                                                                    */
    x2cModel.blocks.sguide.sline.bAdd48.In1 =
        &x2cModel.blocks.sguide.sline.bMult81.Out;
    x2cModel.blocks.sguide.sline.bAdd48.In2 =
        &x2cModel.blocks.sguide.sline.bMult82.Out;

    /* Block Add49                                                                                                    */
    x2cModel.blocks.sguide.sline.bAdd49.In1 =
        &x2cModel.blocks.sguide.sline.bMult85.Out;
    x2cModel.blocks.sguide.sline.bAdd49.In2 =
        &x2cModel.blocks.sguide.sline.bMult86.Out;

    /* Block Atan21                                                                                                   */
    x2cModel.blocks.sguide.sline.bAtan21.y =
        &x2cModel.blocks.sguide.sline.bGain24.Out;
    x2cModel.blocks.sguide.sline.bAtan21.x =
        &x2cModel.blocks.sguide.sline.bc_1p0.Out;

    /* Block Cos7                                                                                                     */
    x2cModel.blocks.sguide.sline.bCos7.In =
        &x2cModel.blocks.sguide.sline.bchi_q.Out;

    /* Block Div14                                                                                                    */
    x2cModel.blocks.sguide.sline.bDiv14.Num =
        &x2cModel.inports.bpath_q_e;
    x2cModel.blocks.sguide.sline.bDiv14.Den =
        &x2cModel.blocks.sguide.sline.bqne.Out;

    /* Block Div15                                                                                                    */
    x2cModel.blocks.sguide.sline.bDiv15.Num =
        &x2cModel.blocks.sguide.sline.bNegation7.Out;
    x2cModel.blocks.sguide.sline.bDiv15.Den =
        &x2cModel.blocks.sguide.sline.bqne.Out;

    /* Block Div16                                                                                                    */
    x2cModel.blocks.sguide.sline.bDiv16.Num =
        &x2cModel.inports.bpath_q_d;
    x2cModel.blocks.sguide.sline.bDiv16.Den =
        &x2cModel.blocks.sguide.sline.bqne.Out;

    /* Block Gain24                                                                                                   */
    x2cModel.blocks.sguide.sline.bGain24.In =
        &x2cModel.blocks.sguide.sline.bSub31.Out;

    /* Block Gain25                                                                                                   */
    x2cModel.blocks.sguide.sline.bGain25.In =
        &x2cModel.blocks.sguide.sline.bAtan21.Out;

    /* Block Mult77                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult77.In1 =
        &x2cModel.blocks.sguide.sline.bCos7.Out;
    x2cModel.blocks.sguide.sline.bMult77.In2 =
        &x2cModel.blocks.sguide.sline.bSub30.Out;

    /* Block Mult78                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult78.In1 =
        &x2cModel.blocks.sguide.sline.bSin7.Out;
    x2cModel.blocks.sguide.sline.bMult78.In2 =
        &x2cModel.blocks.sguide.sline.bSub29.Out;

    /* Block Mult79                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult79.In1 =
        &x2cModel.inports.bpath_q_n;
    x2cModel.blocks.sguide.sline.bMult79.In2 =
        &x2cModel.inports.bpath_q_n;

    /* Block Mult80                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult80.In1 =
        &x2cModel.inports.bpath_q_e;
    x2cModel.blocks.sguide.sline.bMult80.In2 =
        &x2cModel.inports.bpath_q_e;

    /* Block Mult81                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult81.In1 =
        &x2cModel.blocks.sguide.sline.bSub29.Out;
    x2cModel.blocks.sguide.sline.bMult81.In2 =
        &x2cModel.blocks.sguide.sline.bDiv14.Out;

    /* Block Mult82                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult82.In1 =
        &x2cModel.blocks.sguide.sline.bSub30.Out;
    x2cModel.blocks.sguide.sline.bMult82.In2 =
        &x2cModel.blocks.sguide.sline.bDiv15.Out;

    /* Block Mult83                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult83.In1 =
        &x2cModel.blocks.sguide.sline.bAdd48.Out;
    x2cModel.blocks.sguide.sline.bMult83.In2 =
        &x2cModel.blocks.sguide.sline.bDiv14.Out;

    /* Block Mult84                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult84.In1 =
        &x2cModel.blocks.sguide.sline.bAdd48.Out;
    x2cModel.blocks.sguide.sline.bMult84.In2 =
        &x2cModel.blocks.sguide.sline.bDiv15.Out;

    /* Block Mult85                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult85.In1 =
        &x2cModel.blocks.sguide.sline.bSub33.Out;
    x2cModel.blocks.sguide.sline.bMult85.In2 =
        &x2cModel.blocks.sguide.sline.bSub33.Out;

    /* Block Mult86                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult86.In1 =
        &x2cModel.blocks.sguide.sline.bSub34.Out;
    x2cModel.blocks.sguide.sline.bMult86.In2 =
        &x2cModel.blocks.sguide.sline.bSub34.Out;

    /* Block Mult87                                                                                                   */
    x2cModel.blocks.sguide.sline.bMult87.In1 =
        &x2cModel.blocks.sguide.sline.bSqrt1.Out;
    x2cModel.blocks.sguide.sline.bMult87.In2 =
        &x2cModel.blocks.sguide.sline.bDiv16.Out;

    /* Block Negation7                                                                                                */
    x2cModel.blocks.sguide.sline.bNegation7.In =
        &x2cModel.inports.bpath_q_n;

    /* Block Negation8                                                                                                */
    x2cModel.blocks.sguide.sline.bNegation8.In =
        &x2cModel.inports.bpath_r_d;

    /* Block Sin7                                                                                                     */
    x2cModel.blocks.sguide.sline.bSin7.In =
        &x2cModel.blocks.sguide.sline.bchi_q.Out;

    /* Block Sqrt1                                                                                                    */
    x2cModel.blocks.sguide.sline.bSqrt1.In =
        &x2cModel.blocks.sguide.sline.bAdd49.Out;

    /* Block Sub29                                                                                                    */
    x2cModel.blocks.sguide.sline.bSub29.Plus =
        &x2cModel.blocks.ssel.bpn.Out;
    x2cModel.blocks.sguide.sline.bSub29.Minus =
        &x2cModel.inports.bpath_r_n;

    /* Block Sub30                                                                                                    */
    x2cModel.blocks.sguide.sline.bSub30.Plus =
        &x2cModel.blocks.ssel.bpe.Out;
    x2cModel.blocks.sguide.sline.bSub30.Minus =
        &x2cModel.inports.bpath_r_e;

    /* Block Sub31                                                                                                    */
    x2cModel.blocks.sguide.sline.bSub31.Plus =
        &x2cModel.blocks.sguide.sline.bMult77.Out;
    x2cModel.blocks.sguide.sline.bSub31.Minus =
        &x2cModel.blocks.sguide.sline.bMult78.Out;

    /* Block Sub32                                                                                                    */
    x2cModel.blocks.sguide.sline.bSub32.Plus =
        &x2cModel.blocks.sguide.sline.buSub3.Out;
    x2cModel.blocks.sguide.sline.bSub32.Minus =
        &x2cModel.blocks.sguide.sline.bGain25.Out;

    /* Block Sub33                                                                                                    */
    x2cModel.blocks.sguide.sline.bSub33.Plus =
        &x2cModel.blocks.sguide.sline.bSub29.Out;
    x2cModel.blocks.sguide.sline.bSub33.Minus =
        &x2cModel.blocks.sguide.sline.bMult83.Out;

    /* Block Sub34                                                                                                    */
    x2cModel.blocks.sguide.sline.bSub34.Plus =
        &x2cModel.blocks.sguide.sline.bSub30.Out;
    x2cModel.blocks.sguide.sline.bSub34.Minus =
        &x2cModel.blocks.sguide.sline.bMult84.Out;

    /* Block Sub35                                                                                                    */
    x2cModel.blocks.sguide.sline.bSub35.Plus =
        &x2cModel.blocks.sguide.sline.bNegation8.Out;
    x2cModel.blocks.sguide.sline.bSub35.Minus =
        &x2cModel.blocks.sguide.sline.bMult87.Out;

    /* Block c_1p0                                                                                                    */

    /* Block chi_q                                                                                                    */
    x2cModel.blocks.sguide.sline.bchi_q.y =
        &x2cModel.inports.bpath_q_e;
    x2cModel.blocks.sguide.sline.bchi_q.x =
        &x2cModel.inports.bpath_q_n;

    /* Block qne                                                                                                      */
    x2cModel.blocks.sguide.sline.bqne.In =
        &x2cModel.blocks.sguide.sline.bAdd47.Out;

    /* Block uSub3                                                                                                    */
    x2cModel.blocks.sguide.sline.buSub3.Plus =
        &x2cModel.blocks.sguide.sline.bchi_q.Out;
    x2cModel.blocks.sguide.sline.buSub3.Minus =
        &x2cModel.blocks.ssel.bchi.Out;

    /* Block Add50                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bAdd50.In1 =
        &x2cModel.blocks.sguide.sorbit.bMult88.Out;
    x2cModel.blocks.sguide.sorbit.bAdd50.In2 =
        &x2cModel.blocks.sguide.sorbit.bMult89.Out;

    /* Block Add51                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bAdd51.In1 =
        &x2cModel.blocks.sguide.sorbit.bAtan22.Out;
    x2cModel.blocks.sguide.sorbit.bAdd51.In2 =
        &x2cModel.blocks.sguide.sorbit.bc_1p5707963267948966.Out;

    /* Block Add52                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bAdd52.In1 =
        &x2cModel.blocks.sguide.sorbit.buSub4.Out;
    x2cModel.blocks.sguide.sorbit.bAdd52.In2 =
        &x2cModel.blocks.sguide.sorbit.bMult90.Out;

    /* Block Atan22                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bAtan22.y =
        &x2cModel.blocks.sguide.sorbit.bGain26.Out;
    x2cModel.blocks.sguide.sorbit.bAtan22.x =
        &x2cModel.blocks.sguide.sorbit.bc_1p0.Out;

    /* Block Atan23                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bAtan23.y =
        &x2cModel.blocks.sguide.sorbit.bDiv18.Out;
    x2cModel.blocks.sguide.sorbit.bAtan23.x =
        &x2cModel.blocks.sguide.sorbit.bc_1p0.Out;

    /* Block Div17                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bDiv17.Num =
        &x2cModel.blocks.sguide.sorbit.bSub38.Out;
    x2cModel.blocks.sguide.sorbit.bDiv17.Den =
        &x2cModel.inports.bpath_rho;

    /* Block Div18                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bDiv18.Num =
        &x2cModel.blocks.sguide.sorbit.bMult91.Out;
    x2cModel.blocks.sguide.sorbit.bDiv18.Den =
        &x2cModel.blocks.sguide.sorbit.bGain27.Out;

    /* Block Gain26                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bGain26.In =
        &x2cModel.blocks.sguide.sorbit.bDiv17.Out;

    /* Block Gain27                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bGain27.In =
        &x2cModel.inports.bpath_rho;

    /* Block Mult88                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bMult88.In1 =
        &x2cModel.blocks.sguide.sorbit.bSub36.Out;
    x2cModel.blocks.sguide.sorbit.bMult88.In2 =
        &x2cModel.blocks.sguide.sorbit.bSub36.Out;

    /* Block Mult89                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bMult89.In1 =
        &x2cModel.blocks.sguide.sorbit.bSub37.Out;
    x2cModel.blocks.sguide.sorbit.bMult89.In2 =
        &x2cModel.blocks.sguide.sorbit.bSub37.Out;

    /* Block Mult90                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bMult90.In1 =
        &x2cModel.inports.bpath_lambda;
    x2cModel.blocks.sguide.sorbit.bMult90.In2 =
        &x2cModel.blocks.sguide.sorbit.bAdd51.Out;

    /* Block Mult91                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bMult91.In1 =
        &x2cModel.blocks.ssel.bVg.Out;
    x2cModel.blocks.sguide.sorbit.bMult91.In2 =
        &x2cModel.blocks.ssel.bVg.Out;

    /* Block Mult92                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bMult92.In1 =
        &x2cModel.inports.bpath_lambda;
    x2cModel.blocks.sguide.sorbit.bMult92.In2 =
        &x2cModel.blocks.sguide.sorbit.bAtan23.Out;

    /* Block Negation9                                                                                                */
    x2cModel.blocks.sguide.sorbit.bNegation9.In =
        &x2cModel.inports.bpath_c_d;

    /* Block Sub36                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bSub36.Plus =
        &x2cModel.blocks.ssel.bpn.Out;
    x2cModel.blocks.sguide.sorbit.bSub36.Minus =
        &x2cModel.inports.bpath_c_n;

    /* Block Sub37                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bSub37.Plus =
        &x2cModel.blocks.ssel.bpe.Out;
    x2cModel.blocks.sguide.sorbit.bSub37.Minus =
        &x2cModel.inports.bpath_c_e;

    /* Block Sub38                                                                                                    */
    x2cModel.blocks.sguide.sorbit.bSub38.Plus =
        &x2cModel.blocks.sguide.sorbit.bdist.Out;
    x2cModel.blocks.sguide.sorbit.bSub38.Minus =
        &x2cModel.inports.bpath_rho;

    /* Block c_0p0                                                                                                    */

    /* Block c_1p0                                                                                                    */

    /* Block c_1p5707963267948966                                                                                     */

    /* Block chi_err                                                                                                  */
    x2cModel.blocks.sguide.sorbit.bchi_err.Plus =
        &x2cModel.blocks.sguide.sorbit.bAdd52.Out;
    x2cModel.blocks.sguide.sorbit.bchi_err.Minus =
        &x2cModel.blocks.sguide.sorbit.bc_0p0.Out;

    /* Block dist                                                                                                     */
    x2cModel.blocks.sguide.sorbit.bdist.In =
        &x2cModel.blocks.sguide.sorbit.bAdd50.Out;

    /* Block uSub4                                                                                                    */
    x2cModel.blocks.sguide.sorbit.buSub4.Plus =
        &x2cModel.blocks.sguide.sorbit.bvarphi.Out;
    x2cModel.blocks.sguide.sorbit.buSub4.Minus =
        &x2cModel.blocks.ssel.bchi.Out;

    /* Block varphi                                                                                                   */
    x2cModel.blocks.sguide.sorbit.bvarphi.y =
        &x2cModel.blocks.sguide.sorbit.bSub37.Out;
    x2cModel.blocks.sguide.sorbit.bvarphi.x =
        &x2cModel.blocks.sguide.sorbit.bSub36.Out;

    /* Block phi_ff                                                                                                   */
    x2cModel.blocks.sguide.bphi_ff.In1 =
        &x2cModel.blocks.sguide.bphi_ff_path.Out;
    x2cModel.blocks.sguide.bphi_ff.Switch =
        &x2cModel.inports.bmode_guide;
    x2cModel.blocks.sguide.bphi_ff.In3 =
        &x2cModel.blocks.sguide.bc_0p0.Out;

    /* Block phi_ff_path                                                                                              */
    x2cModel.blocks.sguide.bphi_ff_path.In1 =
        &x2cModel.blocks.sguide.sorbit.bMult92.Out;
    x2cModel.blocks.sguide.bphi_ff_path.Switch =
        &x2cModel.inports.bpath_type;
    x2cModel.blocks.sguide.bphi_ff_path.In3 =
        &x2cModel.blocks.sguide.bc_0p0.Out;

    /* Block uSub5                                                                                                    */
    x2cModel.blocks.sguide.buSub5.Plus =
        &x2cModel.blocks.sguide.sline.bSub32.Out;
    x2cModel.blocks.sguide.buSub5.Minus =
        &x2cModel.blocks.sguide.bc_0p0.Out;

    /* Block uSub6                                                                                                    */
    x2cModel.blocks.sguide.buSub6.Plus =
        &x2cModel.inports.bcmd_chi;
    x2cModel.blocks.sguide.buSub6.Minus =
        &x2cModel.blocks.ssel.bchi.Out;

    /* Block Add53                                                                                                    */
    x2cModel.blocks.slat.bAdd53.In1 =
        &x2cModel.blocks.slat.bcourse_pi.Out;
    x2cModel.blocks.slat.bAdd53.In2 =
        &x2cModel.blocks.sguide.bphi_ff.Out;

    /* Block Gain28                                                                                                   */
    x2cModel.blocks.slat.bGain28.In =
        &x2cModel.blocks.slat.bSub39.Out;

    /* Block Gain29                                                                                                   */
    x2cModel.blocks.slat.bGain29.In =
        &x2cModel.blocks.ssel.bp.Out;

    /* Block Sub39                                                                                                    */
    x2cModel.blocks.slat.bSub39.Plus =
        &x2cModel.blocks.slat.bphi_c.Out;
    x2cModel.blocks.slat.bSub39.Minus =
        &x2cModel.blocks.ssel.bphi.Out;

    /* Block Sub40                                                                                                    */
    x2cModel.blocks.slat.bSub40.Plus =
        &x2cModel.blocks.slat.bGain28.Out;
    x2cModel.blocks.slat.bSub40.Minus =
        &x2cModel.blocks.slat.bGain29.Out;

    /* Block c_0p0                                                                                                    */

    /* Block c_0p7853981633974483                                                                                     */

    /* Block c_m0p7853981633974483                                                                                    */

    /* Block course_pi                                                                                                */
    x2cModel.blocks.slat.bcourse_pi.In =
        &x2cModel.blocks.sguide.bchi_err.Out;
    x2cModel.blocks.slat.bcourse_pi.Init =
        &x2cModel.blocks.slat.bc_0p0.Out;
    x2cModel.blocks.slat.bcourse_pi.max =
        &x2cModel.blocks.slat.bc_0p7853981633974483.Out;
    x2cModel.blocks.slat.bcourse_pi.min =
        &x2cModel.blocks.slat.bc_m0p7853981633974483.Out;
    x2cModel.blocks.slat.bcourse_pi.Enable =
        &x2cModel.blocks.slat.benable.Out;

    /* Block delta_a                                                                                                  */
    x2cModel.blocks.slat.bdelta_a.In =
        &x2cModel.blocks.slat.bSub40.Out;

    /* Block delta_r                                                                                                  */
    x2cModel.blocks.slat.bdelta_r.In =
        &x2cModel.blocks.slat.bwashout.Out;

    /* Block enable                                                                                                   */

    /* Block phi_c                                                                                                    */
    x2cModel.blocks.slat.bphi_c.In =
        &x2cModel.blocks.slat.bAdd53.Out;

    /* Block washout                                                                                                  */
    x2cModel.blocks.slat.bwashout.In =
        &x2cModel.blocks.ssel.br.Out;

    /* Block Add54                                                                                                    */
    x2cModel.blocks.slon.bAdd54.In1 =
        &x2cModel.blocks.slon.bGain31.Out;
    x2cModel.blocks.slon.bAdd54.In2 =
        &x2cModel.blocks.slon.bGain30.Out;

    /* Block B_pi                                                                                                     */
    x2cModel.blocks.slon.bB_pi.In =
        &x2cModel.blocks.slon.bSub45.Out;
    x2cModel.blocks.slon.bB_pi.Init =
        &x2cModel.blocks.slon.bc_0p0.Out;
    x2cModel.blocks.slon.bB_pi.max =
        &x2cModel.blocks.slon.bc_0p5235987755982988.Out;
    x2cModel.blocks.slon.bB_pi.min =
        &x2cModel.blocks.slon.bc_m0p5235987755982988.Out;
    x2cModel.blocks.slon.bB_pi.Enable =
        &x2cModel.blocks.slon.benable.Out;

    /* Block E_pi                                                                                                     */
    x2cModel.blocks.slon.bE_pi.In =
        &x2cModel.blocks.slon.bAdd54.Out;
    x2cModel.blocks.slon.bE_pi.Init =
        &x2cModel.blocks.slon.bc_0p7735177207435225.Out;
    x2cModel.blocks.slon.bE_pi.max =
        &x2cModel.blocks.slon.bc_1p0.Out;
    x2cModel.blocks.slon.bE_pi.min =
        &x2cModel.blocks.slon.bc_0p0.Out;
    x2cModel.blocks.slon.bE_pi.Enable =
        &x2cModel.blocks.slon.benable.Out;

    /* Block Gain30                                                                                                   */
    x2cModel.blocks.slon.bGain30.In =
        &x2cModel.blocks.slon.bSub43.Out;

    /* Block Gain31                                                                                                   */
    x2cModel.blocks.slon.bGain31.In =
        &x2cModel.blocks.slon.bh_err_sat.Out;

    /* Block Gain32                                                                                                   */
    x2cModel.blocks.slon.bGain32.In =
        &x2cModel.blocks.slon.bSub46.Out;

    /* Block Gain33                                                                                                   */
    x2cModel.blocks.slon.bGain33.In =
        &x2cModel.blocks.ssel.bq.Out;

    /* Block Mult93                                                                                                   */
    x2cModel.blocks.slon.bMult93.In1 =
        &x2cModel.inports.bcmd_Va;
    x2cModel.blocks.slon.bMult93.In2 =
        &x2cModel.inports.bcmd_Va;

    /* Block Mult94                                                                                                   */
    x2cModel.blocks.slon.bMult94.In1 =
        &x2cModel.blocks.ssel.bVa.Out;
    x2cModel.blocks.slon.bMult94.In2 =
        &x2cModel.blocks.ssel.bVa.Out;

    /* Block Sub41                                                                                                    */
    x2cModel.blocks.slon.bSub41.Plus =
        &x2cModel.blocks.sguide.bh_c.Out;
    x2cModel.blocks.slon.bSub41.Minus =
        &x2cModel.blocks.ssel.bh.Out;

    /* Block Sub42                                                                                                    */
    x2cModel.blocks.slon.bSub42.Plus =
        &x2cModel.inports.bcmd_Va;
    x2cModel.blocks.slon.bSub42.Minus =
        &x2cModel.blocks.ssel.bVa.Out;

    /* Block Sub43                                                                                                    */
    x2cModel.blocks.slon.bSub43.Plus =
        &x2cModel.blocks.slon.bMult93.Out;
    x2cModel.blocks.slon.bSub43.Minus =
        &x2cModel.blocks.slon.bMult94.Out;

    /* Block Sub44                                                                                                    */
    x2cModel.blocks.slon.bSub44.Plus =
        &x2cModel.blocks.sguide.bh_c.Out;
    x2cModel.blocks.slon.bSub44.Minus =
        &x2cModel.blocks.ssel.bh.Out;

    /* Block Sub45                                                                                                    */
    x2cModel.blocks.slon.bSub45.Plus =
        &x2cModel.blocks.slon.bGain31.Out;
    x2cModel.blocks.slon.bSub45.Minus =
        &x2cModel.blocks.slon.bGain30.Out;

    /* Block Sub46                                                                                                    */
    x2cModel.blocks.slon.bSub46.Plus =
        &x2cModel.blocks.slon.btheta_c.Out;
    x2cModel.blocks.slon.bSub46.Minus =
        &x2cModel.blocks.ssel.btheta.Out;

    /* Block Sub47                                                                                                    */
    x2cModel.blocks.slon.bSub47.Plus =
        &x2cModel.blocks.slon.bGain32.Out;
    x2cModel.blocks.slon.bSub47.Minus =
        &x2cModel.blocks.slon.bGain33.Out;

    /* Block Va_pi                                                                                                    */
    x2cModel.blocks.slon.bVa_pi.In =
        &x2cModel.blocks.slon.bSub42.Out;
    x2cModel.blocks.slon.bVa_pi.Init =
        &x2cModel.blocks.slon.bc_0p7735177207435225.Out;
    x2cModel.blocks.slon.bVa_pi.max =
        &x2cModel.blocks.slon.bc_1p0.Out;
    x2cModel.blocks.slon.bVa_pi.min =
        &x2cModel.blocks.slon.bc_0p0.Out;
    x2cModel.blocks.slon.bVa_pi.Enable =
        &x2cModel.blocks.slon.benable.Out;

    /* Block alt_pi                                                                                                   */
    x2cModel.blocks.slon.balt_pi.In =
        &x2cModel.blocks.slon.bSub41.Out;
    x2cModel.blocks.slon.balt_pi.Init =
        &x2cModel.blocks.slon.bc_0p0.Out;
    x2cModel.blocks.slon.balt_pi.max =
        &x2cModel.blocks.slon.bc_0p5235987755982988.Out;
    x2cModel.blocks.slon.balt_pi.min =
        &x2cModel.blocks.slon.bc_m0p5235987755982988.Out;
    x2cModel.blocks.slon.balt_pi.Enable =
        &x2cModel.blocks.slon.benable.Out;

    /* Block c_0p0                                                                                                    */

    /* Block c_0p5235987755982988                                                                                     */

    /* Block c_0p7735177207435225                                                                                     */

    /* Block c_1p0                                                                                                    */

    /* Block c_m0p5235987755982988                                                                                    */

    /* Block delta_e                                                                                                  */
    x2cModel.blocks.slon.bdelta_e.In =
        &x2cModel.blocks.slon.bSub47.Out;

    /* Block delta_t                                                                                                  */
    x2cModel.blocks.slon.bdelta_t.In1 =
        &x2cModel.blocks.slon.bE_pi.Out;
    x2cModel.blocks.slon.bdelta_t.Switch =
        &x2cModel.inports.bmode_lon;
    x2cModel.blocks.slon.bdelta_t.In3 =
        &x2cModel.blocks.slon.bVa_pi.Out;

    /* Block enable                                                                                                   */

    /* Block h_err_sat                                                                                                */
    x2cModel.blocks.slon.bh_err_sat.In =
        &x2cModel.blocks.slon.bSub44.Out;

    /* Block theta_c                                                                                                  */
    x2cModel.blocks.slon.btheta_c.In1 =
        &x2cModel.blocks.slon.bB_pi.Out;
    x2cModel.blocks.slon.btheta_c.Switch =
        &x2cModel.inports.bmode_lon;
    x2cModel.blocks.slon.btheta_c.In3 =
        &x2cModel.blocks.slon.balt_pi.Out;

    /* Block Va                                                                                                       */
    x2cModel.blocks.ssel.bVa.In1 =
        &x2cModel.inports.btrue_Va;
    x2cModel.blocks.ssel.bVa.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.bVa.In3 =
        &x2cModel.blocks.sest.bVa.Out;

    /* Block Vg                                                                                                       */
    x2cModel.blocks.ssel.bVg.In1 =
        &x2cModel.inports.btrue_Vg;
    x2cModel.blocks.ssel.bVg.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.bVg.In3 =
        &x2cModel.blocks.sest.bVg.Out;

    /* Block chi                                                                                                      */
    x2cModel.blocks.ssel.bchi.In1 =
        &x2cModel.inports.btrue_chi;
    x2cModel.blocks.ssel.bchi.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.bchi.In3 =
        &x2cModel.blocks.sest.sgps.bchi.Out;

    /* Block h                                                                                                        */
    x2cModel.blocks.ssel.bh.In1 =
        &x2cModel.inports.btrue_h;
    x2cModel.blocks.ssel.bh.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.bh.In3 =
        &x2cModel.blocks.sest.bh.Out;

    /* Block p                                                                                                        */
    x2cModel.blocks.ssel.bp.In1 =
        &x2cModel.inports.btrue_p;
    x2cModel.blocks.ssel.bp.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.bp.In3 =
        &x2cModel.blocks.sest.bp.Out;

    /* Block pe                                                                                                       */
    x2cModel.blocks.ssel.bpe.In1 =
        &x2cModel.inports.btrue_pe;
    x2cModel.blocks.ssel.bpe.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.bpe.In3 =
        &x2cModel.blocks.sest.sgps.bpe.Out;

    /* Block phi                                                                                                      */
    x2cModel.blocks.ssel.bphi.In1 =
        &x2cModel.inports.btrue_phi;
    x2cModel.blocks.ssel.bphi.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.bphi.In3 =
        &x2cModel.blocks.sest.sekf.smeas.bphi.Out;

    /* Block pn                                                                                                       */
    x2cModel.blocks.ssel.bpn.In1 =
        &x2cModel.inports.btrue_pn;
    x2cModel.blocks.ssel.bpn.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.bpn.In3 =
        &x2cModel.blocks.sest.sgps.bpn.Out;

    /* Block q                                                                                                        */
    x2cModel.blocks.ssel.bq.In1 =
        &x2cModel.inports.btrue_q;
    x2cModel.blocks.ssel.bq.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.bq.In3 =
        &x2cModel.blocks.sest.bq.Out;

    /* Block r                                                                                                        */
    x2cModel.blocks.ssel.br.In1 =
        &x2cModel.inports.btrue_r;
    x2cModel.blocks.ssel.br.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.br.In3 =
        &x2cModel.blocks.sest.br.Out;

    /* Block theta                                                                                                    */
    x2cModel.blocks.ssel.btheta.In1 =
        &x2cModel.inports.btrue_theta;
    x2cModel.blocks.ssel.btheta.Switch =
        &x2cModel.inports.bmode_est;
    x2cModel.blocks.ssel.btheta.In3 =
        &x2cModel.blocks.sest.sekf.smeas.btheta.Out;

    /******************************************************************************************************************/
    /**                                                 Link Outports                                                **/
    /******************************************************************************************************************/
    x2cModel.outports.bo_delta_a =
        &x2cModel.blocks.slat.bdelta_a.Out;
    x2cModel.outports.bo_delta_e =
        &x2cModel.blocks.slon.bdelta_e.Out;
    x2cModel.outports.bo_delta_r =
        &x2cModel.blocks.slat.bdelta_r.Out;
    x2cModel.outports.bo_delta_t =
        &x2cModel.blocks.slon.bdelta_t.Out;
    x2cModel.outports.bo_est_Va =
        &x2cModel.blocks.ssel.bVa.Out;
    x2cModel.outports.bo_est_Vg =
        &x2cModel.blocks.ssel.bVg.Out;
    x2cModel.outports.bo_est_chi =
        &x2cModel.blocks.ssel.bchi.Out;
    x2cModel.outports.bo_est_h =
        &x2cModel.blocks.ssel.bh.Out;
    x2cModel.outports.bo_est_p =
        &x2cModel.blocks.ssel.bp.Out;
    x2cModel.outports.bo_est_pe =
        &x2cModel.blocks.ssel.bpe.Out;
    x2cModel.outports.bo_est_phi =
        &x2cModel.blocks.ssel.bphi.Out;
    x2cModel.outports.bo_est_pn =
        &x2cModel.blocks.ssel.bpn.Out;
    x2cModel.outports.bo_est_q =
        &x2cModel.blocks.ssel.bq.Out;
    x2cModel.outports.bo_est_r =
        &x2cModel.blocks.ssel.br.Out;
    x2cModel.outports.bo_est_theta =
        &x2cModel.blocks.ssel.btheta.Out;
    x2cModel.outports.bo_ref_chi =
        &x2cModel.blocks.sguide.bchi_c.Out;
    x2cModel.outports.bo_ref_h =
        &x2cModel.blocks.sguide.bh_c.Out;
    x2cModel.outports.bo_ref_phi =
        &x2cModel.blocks.slat.bphi_c.Out;
    x2cModel.outports.bo_ref_theta =
        &x2cModel.blocks.slon.btheta_c.Out;

    /******************************************************************************************************************/
    /**                                           Run Block Init Functions                                           **/
    /******************************************************************************************************************/
    Gain_Float32_Init(&x2cModel.blocks.sest.bGain1);
    Sqrt_Float32_Init(&x2cModel.blocks.sest.bVa);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.bVg);
    Gain_Float32_Init(&x2cModel.blocks.sest.bVg_a);
    Gain_Float32_Init(&x2cModel.blocks.sest.bVg_b);
    Add_Float32_Init(&x2cModel.blocks.sest.bVg_mix);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.bVg_z);
    Constant_Float32_Init(&x2cModel.blocks.sest.bc_1p0);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.bGain2);
    Negation_Float32_Init(&x2cModel.blocks.sest.sekf.bNegation1);
    Negation_Float32_Init(&x2cModel.blocks.sest.sekf.bNegation2);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.bP11_k);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sekf.bP11_z);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.bP12_k);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sekf.bP12_z);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.bP22_k);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sekf.bP22_z);
    Saturation_Float32_Init(&x2cModel.blocks.sest.sekf.bSaturation1);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.bc_0p0);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.bc_0p030461741978670857);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.bc_1p0);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.bfirst);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bAdd17);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bAdd18);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bAdd19);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bAdd20);
    Cos_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bCos3);
    Cos_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bCos4);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bGain11);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bGain12);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bGain13);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bGain14);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bGain15);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bGain16);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult21);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult22);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult23);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult24);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult25);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult26);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult27);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult28);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult29);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult30);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult31);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult32);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult33);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult34);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult35);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bMult36);
    Negation_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bNegation4);
    Negation_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bNegation5);
    Negation_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bNegation6);
    Sin_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bSin3);
    Sin_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bSin4);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bSub3);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bSub4);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bSub5);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bSub6);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bc_0p0);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bc_9p81);
    uSub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.bphi);
    Saturation_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.btheta);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bAdd21);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bAdd22);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bAdd23);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bAdd24);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bDiv3);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bDiv4);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bDiv5);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bK1);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bK2);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult37);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult38);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult39);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult40);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult41);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult42);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult43);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult44);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult45);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bMult46);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bSub10);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bSub11);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bSub7);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bSub8);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bSub9);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bc_0p0);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bc_0p5);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bc_3p84);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sx.bgate);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd25);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd26);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd27);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd28);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd29);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd30);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd31);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd32);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bDiv6);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bDiv7);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bDiv8);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bK1);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bK2);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult47);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult48);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult49);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult50);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult51);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult52);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult53);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult54);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult55);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult56);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult57);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult58);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult59);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bMult60);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bSub12);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bSub13);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bSub14);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bSub15);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bSub16);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bSub17);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bc_0p0);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bc_3p84);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bc_8p0);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sy.bgate);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd33);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd34);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd35);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd36);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd37);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd38);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd39);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd40);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bDiv10);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bDiv11);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bDiv9);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bK1);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bK2);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult61);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult62);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult63);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult64);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult65);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult66);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult67);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult68);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult69);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult70);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult71);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult72);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult73);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bMult74);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bSub18);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bSub19);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bSub20);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bSub21);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bSub22);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bSub23);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bc_0p0);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bc_0p5);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bc_3p84);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.smeas.sz.bgate);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.bone);
    Atan2_Float32_Init(&x2cModel.blocks.sest.sekf.bphi_acc0);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.bphi_k);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sekf.bphi_z);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd1);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd10);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd11);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd12);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd13);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd14);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd15);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd16);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd2);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd3);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd4);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd5);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd6);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd7);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd8);
    Add_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bAdd9);
    Cos_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bCos1);
    Cos_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bCos2);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bDiv1);
    Div_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bDiv2);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bGain10);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bGain3);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bGain4);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bGain5);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bGain6);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bGain7);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bGain8);
    Gain_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bGain9);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult1);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult10);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult11);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult12);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult13);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult14);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult15);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult16);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult17);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult18);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult19);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult2);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult20);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult3);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult4);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult5);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult6);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult7);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult8);
    Mult_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bMult9);
    Negation_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bNegation3);
    Sin_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bSin1);
    Sin_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bSin2);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bSub1);
    Sub_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bSub2);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bc_1em06);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bc_1p0);
    Constant_Float32_Init(&x2cModel.blocks.sest.sekf.sprop.bc_6p148034394395376em06);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sekf.bstarted);
    Asin_Float32_Init(&x2cModel.blocks.sest.sekf.btheta_acc0);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sekf.btheta_k);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sekf.btheta_z);
    Sub_Float32_Init(&x2cModel.blocks.sest.bfirst);
    Abs_Float32_Init(&x2cModel.blocks.sest.sgps.bAbs1);
    Abs_Float32_Init(&x2cModel.blocks.sest.sgps.bAbs2);
    Abs_Float32_Init(&x2cModel.blocks.sest.sgps.bAbs3);
    Add_Float32_Init(&x2cModel.blocks.sest.sgps.bAdd41);
    Add_Float32_Init(&x2cModel.blocks.sest.sgps.bAdd42);
    Add_Float32_Init(&x2cModel.blocks.sest.sgps.bAdd43);
    Add_Float32_Init(&x2cModel.blocks.sest.sgps.bAdd44);
    Add_Float32_Init(&x2cModel.blocks.sest.sgps.bAdd45);
    Add_Float32_Init(&x2cModel.blocks.sest.sgps.bAdd46);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sgps.bAutoSwitch1);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sgps.bAutoSwitch2);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sgps.bAutoSwitch3);
    Cos_Float32_Init(&x2cModel.blocks.sest.sgps.bCos5);
    Cos_Float32_Init(&x2cModel.blocks.sest.sgps.bCos6);
    Div_Float32_Init(&x2cModel.blocks.sest.sgps.bDiv12);
    Div_Float32_Init(&x2cModel.blocks.sest.sgps.bDiv13);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bGain17);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bGain18);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bGain19);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bGain20);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bGain21);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bGain22);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bGain23);
    Mult_Float32_Init(&x2cModel.blocks.sest.sgps.bMult75);
    Mult_Float32_Init(&x2cModel.blocks.sest.sgps.bMult76);
    Sin_Float32_Init(&x2cModel.blocks.sest.sgps.bSin5);
    Sin_Float32_Init(&x2cModel.blocks.sest.sgps.bSin6);
    Sub_Float32_Init(&x2cModel.blocks.sest.sgps.bSub24);
    Sub_Float32_Init(&x2cModel.blocks.sest.sgps.bSub25);
    Sub_Float32_Init(&x2cModel.blocks.sest.sgps.bSub26);
    Sub_Float32_Init(&x2cModel.blocks.sest.sgps.bSub27);
    Sub_Float32_Init(&x2cModel.blocks.sest.sgps.bSub28);
    Maximum_Float32_Init(&x2cModel.blocks.sest.sgps.bVg_safe);
    Constant_Float32_Init(&x2cModel.blocks.sest.sgps.bc_0p0);
    Constant_Float32_Init(&x2cModel.blocks.sest.sgps.bc_1p0);
    Constant_Float32_Init(&x2cModel.blocks.sest.sgps.bc_5p0);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sgps.bchi);
    uAdd_Float32_Init(&x2cModel.blocks.sest.sgps.bchi_corr);
    uAdd_Float32_Init(&x2cModel.blocks.sest.sgps.bchi_pred);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sgps.bchi_z);
    Sub_Float32_Init(&x2cModel.blocks.sest.sgps.bfirst);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sgps.bgps_chi_z);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bgps_chi_z_in);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sgps.bgps_e_z);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bgps_e_z_in);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sgps.bgps_n_z);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bgps_n_z_in);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sgps.bnew_fix);
    Gain_Float32_Init(&x2cModel.blocks.sest.sgps.bone);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sgps.bpe);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sgps.bpe_z);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.sgps.bpn);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sgps.bpn_z);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.sgps.bstarted);
    uSub_Float32_Init(&x2cModel.blocks.sest.sgps.buSub1);
    uSub_Float32_Init(&x2cModel.blocks.sest.sgps.buSub2);
    Gain_Float32_Init(&x2cModel.blocks.sest.bh);
    Gain_Float32_Init(&x2cModel.blocks.sest.bone);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.bp);
    Gain_Float32_Init(&x2cModel.blocks.sest.bp_a);
    Gain_Float32_Init(&x2cModel.blocks.sest.bp_b);
    Add_Float32_Init(&x2cModel.blocks.sest.bp_mix);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.bp_z);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.bpd);
    Gain_Float32_Init(&x2cModel.blocks.sest.bpd_a);
    Gain_Float32_Init(&x2cModel.blocks.sest.bpd_b);
    Add_Float32_Init(&x2cModel.blocks.sest.bpd_mix);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.bpd_z);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.bps);
    Gain_Float32_Init(&x2cModel.blocks.sest.bps_a);
    Gain_Float32_Init(&x2cModel.blocks.sest.bps_b);
    Add_Float32_Init(&x2cModel.blocks.sest.bps_mix);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.bps_z);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.bq);
    Gain_Float32_Init(&x2cModel.blocks.sest.bq_a);
    Gain_Float32_Init(&x2cModel.blocks.sest.bq_b);
    Add_Float32_Init(&x2cModel.blocks.sest.bq_mix);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.bq_z);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sest.br);
    Gain_Float32_Init(&x2cModel.blocks.sest.br_a);
    Gain_Float32_Init(&x2cModel.blocks.sest.br_b);
    Add_Float32_Init(&x2cModel.blocks.sest.br_mix);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.br_z);
    LoopBreaker_Float32_Init(&x2cModel.blocks.sest.bstarted);
    Constant_Float32_Init(&x2cModel.blocks.sguide.bc_0p0);
    uAdd_Float32_Init(&x2cModel.blocks.sguide.bchi_c);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sguide.bchi_err);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sguide.bchi_err_path);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sguide.bh_c);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sguide.bh_path);
    Add_Float32_Init(&x2cModel.blocks.sguide.sline.bAdd47);
    Add_Float32_Init(&x2cModel.blocks.sguide.sline.bAdd48);
    Add_Float32_Init(&x2cModel.blocks.sguide.sline.bAdd49);
    Atan2_Float32_Init(&x2cModel.blocks.sguide.sline.bAtan21);
    Cos_Float32_Init(&x2cModel.blocks.sguide.sline.bCos7);
    Div_Float32_Init(&x2cModel.blocks.sguide.sline.bDiv14);
    Div_Float32_Init(&x2cModel.blocks.sguide.sline.bDiv15);
    Div_Float32_Init(&x2cModel.blocks.sguide.sline.bDiv16);
    Gain_Float32_Init(&x2cModel.blocks.sguide.sline.bGain24);
    Gain_Float32_Init(&x2cModel.blocks.sguide.sline.bGain25);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult77);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult78);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult79);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult80);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult81);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult82);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult83);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult84);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult85);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult86);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sline.bMult87);
    Negation_Float32_Init(&x2cModel.blocks.sguide.sline.bNegation7);
    Negation_Float32_Init(&x2cModel.blocks.sguide.sline.bNegation8);
    Sin_Float32_Init(&x2cModel.blocks.sguide.sline.bSin7);
    Sqrt_Float32_Init(&x2cModel.blocks.sguide.sline.bSqrt1);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sline.bSub29);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sline.bSub30);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sline.bSub31);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sline.bSub32);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sline.bSub33);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sline.bSub34);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sline.bSub35);
    Constant_Float32_Init(&x2cModel.blocks.sguide.sline.bc_1p0);
    Atan2_Float32_Init(&x2cModel.blocks.sguide.sline.bchi_q);
    Sqrt_Float32_Init(&x2cModel.blocks.sguide.sline.bqne);
    uSub_Float32_Init(&x2cModel.blocks.sguide.sline.buSub3);
    Add_Float32_Init(&x2cModel.blocks.sguide.sorbit.bAdd50);
    Add_Float32_Init(&x2cModel.blocks.sguide.sorbit.bAdd51);
    Add_Float32_Init(&x2cModel.blocks.sguide.sorbit.bAdd52);
    Atan2_Float32_Init(&x2cModel.blocks.sguide.sorbit.bAtan22);
    Atan2_Float32_Init(&x2cModel.blocks.sguide.sorbit.bAtan23);
    Div_Float32_Init(&x2cModel.blocks.sguide.sorbit.bDiv17);
    Div_Float32_Init(&x2cModel.blocks.sguide.sorbit.bDiv18);
    Gain_Float32_Init(&x2cModel.blocks.sguide.sorbit.bGain26);
    Gain_Float32_Init(&x2cModel.blocks.sguide.sorbit.bGain27);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sorbit.bMult88);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sorbit.bMult89);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sorbit.bMult90);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sorbit.bMult91);
    Mult_Float32_Init(&x2cModel.blocks.sguide.sorbit.bMult92);
    Negation_Float32_Init(&x2cModel.blocks.sguide.sorbit.bNegation9);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sorbit.bSub36);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sorbit.bSub37);
    Sub_Float32_Init(&x2cModel.blocks.sguide.sorbit.bSub38);
    Constant_Float32_Init(&x2cModel.blocks.sguide.sorbit.bc_0p0);
    Constant_Float32_Init(&x2cModel.blocks.sguide.sorbit.bc_1p0);
    Constant_Float32_Init(&x2cModel.blocks.sguide.sorbit.bc_1p5707963267948966);
    uSub_Float32_Init(&x2cModel.blocks.sguide.sorbit.bchi_err);
    Sqrt_Float32_Init(&x2cModel.blocks.sguide.sorbit.bdist);
    uSub_Float32_Init(&x2cModel.blocks.sguide.sorbit.buSub4);
    Atan2_Float32_Init(&x2cModel.blocks.sguide.sorbit.bvarphi);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sguide.bphi_ff);
    AutoSwitch_Float32_Init(&x2cModel.blocks.sguide.bphi_ff_path);
    uSub_Float32_Init(&x2cModel.blocks.sguide.buSub5);
    uSub_Float32_Init(&x2cModel.blocks.sguide.buSub6);
    Add_Float32_Init(&x2cModel.blocks.slat.bAdd53);
    Gain_Float32_Init(&x2cModel.blocks.slat.bGain28);
    Gain_Float32_Init(&x2cModel.blocks.slat.bGain29);
    Sub_Float32_Init(&x2cModel.blocks.slat.bSub39);
    Sub_Float32_Init(&x2cModel.blocks.slat.bSub40);
    Constant_Float32_Init(&x2cModel.blocks.slat.bc_0p0);
    Constant_Float32_Init(&x2cModel.blocks.slat.bc_0p7853981633974483);
    Constant_Float32_Init(&x2cModel.blocks.slat.bc_m0p7853981633974483);
    PILimit_Float32_Init(&x2cModel.blocks.slat.bcourse_pi);
    Saturation_Float32_Init(&x2cModel.blocks.slat.bdelta_a);
    Saturation_Float32_Init(&x2cModel.blocks.slat.bdelta_r);
    Constant_Bool_Init(&x2cModel.blocks.slat.benable);
    Saturation_Float32_Init(&x2cModel.blocks.slat.bphi_c);
    TF1_Float32_Init(&x2cModel.blocks.slat.bwashout);
    Add_Float32_Init(&x2cModel.blocks.slon.bAdd54);
    PILimit_Float32_Init(&x2cModel.blocks.slon.bB_pi);
    PILimit_Float32_Init(&x2cModel.blocks.slon.bE_pi);
    Gain_Float32_Init(&x2cModel.blocks.slon.bGain30);
    Gain_Float32_Init(&x2cModel.blocks.slon.bGain31);
    Gain_Float32_Init(&x2cModel.blocks.slon.bGain32);
    Gain_Float32_Init(&x2cModel.blocks.slon.bGain33);
    Mult_Float32_Init(&x2cModel.blocks.slon.bMult93);
    Mult_Float32_Init(&x2cModel.blocks.slon.bMult94);
    Sub_Float32_Init(&x2cModel.blocks.slon.bSub41);
    Sub_Float32_Init(&x2cModel.blocks.slon.bSub42);
    Sub_Float32_Init(&x2cModel.blocks.slon.bSub43);
    Sub_Float32_Init(&x2cModel.blocks.slon.bSub44);
    Sub_Float32_Init(&x2cModel.blocks.slon.bSub45);
    Sub_Float32_Init(&x2cModel.blocks.slon.bSub46);
    Sub_Float32_Init(&x2cModel.blocks.slon.bSub47);
    PILimit_Float32_Init(&x2cModel.blocks.slon.bVa_pi);
    PILimit_Float32_Init(&x2cModel.blocks.slon.balt_pi);
    Constant_Float32_Init(&x2cModel.blocks.slon.bc_0p0);
    Constant_Float32_Init(&x2cModel.blocks.slon.bc_0p5235987755982988);
    Constant_Float32_Init(&x2cModel.blocks.slon.bc_0p7735177207435225);
    Constant_Float32_Init(&x2cModel.blocks.slon.bc_1p0);
    Constant_Float32_Init(&x2cModel.blocks.slon.bc_m0p5235987755982988);
    Saturation_Float32_Init(&x2cModel.blocks.slon.bdelta_e);
    AutoSwitch_Float32_Init(&x2cModel.blocks.slon.bdelta_t);
    Constant_Bool_Init(&x2cModel.blocks.slon.benable);
    Saturation_Float32_Init(&x2cModel.blocks.slon.bh_err_sat);
    AutoSwitch_Float32_Init(&x2cModel.blocks.slon.btheta_c);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.bVa);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.bVg);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.bchi);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.bh);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.bp);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.bpe);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.bphi);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.bpn);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.bq);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.br);
    AutoSwitch_Float32_Init(&x2cModel.blocks.ssel.btheta);
    Scope_Main_Init(&x2cScope);

    /* Initialize TableStruct tables                                                                                  */
    TableStruct->TFncTable = blockFunctionTable;
    TableStruct->TParamTable = parameterIdTable;
    TableStruct->inportParamTable = inportParamIdTable;
    TableStruct->outportParamTable = outportParamIdTable;
    TableStruct->maskParameterTable = maskParamIdTable;
}

/**********************************************************************************************************************/
/**                                            Run Block Update Functions                                            **/
/**********************************************************************************************************************/
void X2C_Update(void)
{
    X2C_Update_1();
}

/* X2C_Update for blocks with 1*Ts                                                                                    */
void X2C_Update_1(void)
{
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.bVg_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sekf.bP11_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sekf.bP12_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sekf.bP22_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sekf.bphi_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sekf.bstarted);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sekf.btheta_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sgps.bchi_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sgps.bgps_chi_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sgps.bgps_e_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sgps.bgps_n_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sgps.bpe_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sgps.bpn_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.sgps.bstarted);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.bp_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.bpd_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.bps_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.bq_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.br_z);
    LoopBreaker_Float32_Update(&x2cModel.blocks.sest.bstarted);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.bGain2);
    Negation_Float32_Update(&x2cModel.blocks.sest.sekf.bNegation1);
    Negation_Float32_Update(&x2cModel.blocks.sest.sekf.bNegation2);
    Gain_Float32_Update(&x2cModel.blocks.sest.bp_a);
    Saturation_Float32_Update(&x2cModel.blocks.sest.sekf.bSaturation1);
    Atan2_Float32_Update(&x2cModel.blocks.sest.sekf.bphi_acc0);
    Gain_Float32_Update(&x2cModel.blocks.sest.bq_a);
    Gain_Float32_Update(&x2cModel.blocks.sest.br_a);
    Asin_Float32_Update(&x2cModel.blocks.sest.sekf.btheta_acc0);
    Gain_Float32_Update(&x2cModel.blocks.sest.bp_b);
    Gain_Float32_Update(&x2cModel.blocks.sest.bpd_a);
    Add_Float32_Update(&x2cModel.blocks.sest.bp_mix);
    Gain_Float32_Update(&x2cModel.blocks.sest.bq_b);
    Gain_Float32_Update(&x2cModel.blocks.sest.br_b);
    Negation_Float32_Update(&x2cModel.blocks.sguide.sline.bNegation8);
    Gain_Float32_Update(&x2cModel.blocks.sest.bpd_b);
    Add_Float32_Update(&x2cModel.blocks.sest.bq_mix);
    Add_Float32_Update(&x2cModel.blocks.sest.br_mix);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult79);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult80);
    Negation_Float32_Update(&x2cModel.blocks.sguide.sline.bNegation7);
    Atan2_Float32_Update(&x2cModel.blocks.sguide.sline.bchi_q);
    Negation_Float32_Update(&x2cModel.blocks.sguide.sorbit.bNegation9);
    Add_Float32_Update(&x2cModel.blocks.sest.bpd_mix);
    Add_Float32_Update(&x2cModel.blocks.sguide.sline.bAdd47);
    Cos_Float32_Update(&x2cModel.blocks.sguide.sline.bCos7);
    Sin_Float32_Update(&x2cModel.blocks.sguide.sline.bSin7);
    Gain_Float32_Update(&x2cModel.blocks.sguide.sorbit.bGain27);
    Sqrt_Float32_Update(&x2cModel.blocks.sguide.sline.bqne);
    Div_Float32_Update(&x2cModel.blocks.sguide.sline.bDiv14);
    Div_Float32_Update(&x2cModel.blocks.sguide.sline.bDiv15);
    Div_Float32_Update(&x2cModel.blocks.sguide.sline.bDiv16);
    Mult_Float32_Update(&x2cModel.blocks.slon.bMult93);
    Sub_Float32_Update(&x2cModel.blocks.sest.sgps.bSub24);
    Sub_Float32_Update(&x2cModel.blocks.sest.sgps.bSub25);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.bfirst);
    Abs_Float32_Update(&x2cModel.blocks.sest.sgps.bAbs1);
    Abs_Float32_Update(&x2cModel.blocks.sest.sgps.bAbs2);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.bP12_k);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.bP22_k);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.bphi_k);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.btheta_k);
    Add_Float32_Update(&x2cModel.blocks.sest.sgps.bAdd41);
    Cos_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bCos1);
    Cos_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bCos2);
    Sin_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bSin1);
    Sin_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bSin2);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bDiv1);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult11);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult16);
    Sub_Float32_Update(&x2cModel.blocks.sest.bfirst);
    Sub_Float32_Update(&x2cModel.blocks.sest.sgps.bSub26);
    Sub_Float32_Update(&x2cModel.blocks.sest.sgps.bfirst);
    uSub_Float32_Update(&x2cModel.blocks.sest.sgps.buSub2);
    Gain_Float32_Update(&x2cModel.blocks.sest.bVg_b);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.bone);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd6);
    Abs_Float32_Update(&x2cModel.blocks.sest.sgps.bAbs3);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bgps_chi_z_in);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bgps_e_z_in);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bgps_n_z_in);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bone);
    Gain_Float32_Update(&x2cModel.blocks.sest.bone);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.bp);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.bpd);
    Gain_Float32_Update(&x2cModel.blocks.sest.bps_b);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.bq);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.br);
    Gain_Float32_Update(&x2cModel.blocks.sest.bGain1);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bGain4);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult1);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult10);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult12);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult13);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult2);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult4);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult5);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult6);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult7);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult9);
    Add_Float32_Update(&x2cModel.blocks.sest.sgps.bAdd42);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.bp);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.bq);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.br);
    Sqrt_Float32_Update(&x2cModel.blocks.sest.bVa);
    Gain_Float32_Update(&x2cModel.blocks.sest.bVg_a);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.bP11_k);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd1);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd3);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd4);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bSub1);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bSub2);
    Cos_Float32_Update(&x2cModel.blocks.sest.sgps.bCos6);
    Sin_Float32_Update(&x2cModel.blocks.sest.sgps.bSin6);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sgps.bnew_fix);
    Gain_Float32_Update(&x2cModel.blocks.sest.bps_a);
    Gain_Float32_Update(&x2cModel.blocks.slat.bGain29);
    TF1_Float32_Update(&x2cModel.blocks.slat.bwashout);
    Gain_Float32_Update(&x2cModel.blocks.slon.bGain33);
    Add_Float32_Update(&x2cModel.blocks.sest.bVg_mix);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult21);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult22);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult23);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bDiv2);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bGain10);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult3);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult8);
    Negation_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bNegation3);
    Add_Float32_Update(&x2cModel.blocks.sest.bps_mix);
    Saturation_Float32_Update(&x2cModel.blocks.slat.bdelta_r);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.bVa);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.bVg);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bAdd17);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bAdd18);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd16);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd2);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult14);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult15);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult17);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult18);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult19);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bMult20);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.bps);
    Mult_Float32_Update(&x2cModel.blocks.slon.bMult94);
    Sub_Float32_Update(&x2cModel.blocks.slon.bSub42);
    Cos_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bCos4);
    Sin_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bSin4);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bSub7);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd10);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd5);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bGain7);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bGain9);
    Mult_Float32_Update(&x2cModel.blocks.sest.sgps.bMult75);
    Mult_Float32_Update(&x2cModel.blocks.sest.sgps.bMult76);
    Maximum_Float32_Update(&x2cModel.blocks.sest.sgps.bVg_safe);
    Gain_Float32_Update(&x2cModel.blocks.sest.bh);
    Sub_Float32_Update(&x2cModel.blocks.slon.bSub43);
    PILimit_Float32_Update(&x2cModel.blocks.slon.bVa_pi);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.bVg);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult24);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult25);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult26);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult28);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult30);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult32);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult33);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd11);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd13);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd15);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bGain3);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bGain19);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bGain20);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sorbit.bMult91);
    Gain_Float32_Update(&x2cModel.blocks.slon.bGain30);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.bh);
    Cos_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bCos3);
    Negation_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bNegation4);
    Negation_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bNegation6);
    Sin_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bSin3);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bSub3);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult37);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd7);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bGain6);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bGain8);
    Add_Float32_Update(&x2cModel.blocks.sest.sgps.bAdd43);
    Add_Float32_Update(&x2cModel.blocks.sest.sgps.bAdd44);
    Div_Float32_Update(&x2cModel.blocks.sguide.sorbit.bDiv18);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bGain16);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult27);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult29);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult31);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult34);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult35);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bSub6);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bAdd21);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd12);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd14);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd8);
    Sub_Float32_Update(&x2cModel.blocks.sest.sgps.bSub27);
    Sub_Float32_Update(&x2cModel.blocks.sest.sgps.bSub28);
    Atan2_Float32_Update(&x2cModel.blocks.sguide.sorbit.bAtan23);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bAdd20);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bGain11);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bGain12);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bGain13);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bGain14);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bGain15);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult38);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult39);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bSub8);
    Gain_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bGain5);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bGain22);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bGain23);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sorbit.bMult92);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bAdd19);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bMult36);
    Negation_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bNegation5);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bSub4);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bSub5);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult40);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult41);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.sprop.bAdd9);
    Add_Float32_Update(&x2cModel.blocks.sest.sgps.bAdd45);
    Add_Float32_Update(&x2cModel.blocks.sest.sgps.bAdd46);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sguide.bphi_ff_path);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bAdd22);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sgps.bAutoSwitch2);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sgps.bAutoSwitch3);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sguide.bphi_ff);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bDiv3);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bDiv4);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bDiv5);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sgps.bpe);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sgps.bpn);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bgate);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.bpe);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.bpn);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bK1);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bK2);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sline.bSub29);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sline.bSub30);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sorbit.bSub36);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sorbit.bSub37);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult42);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult43);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult44);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult45);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bMult46);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult77);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult78);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult81);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult82);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sorbit.bMult88);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sorbit.bMult89);
    Atan2_Float32_Update(&x2cModel.blocks.sguide.sorbit.bvarphi);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bAdd23);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bAdd24);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bSub10);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bSub11);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sx.bSub9);
    Add_Float32_Update(&x2cModel.blocks.sguide.sline.bAdd48);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sline.bSub31);
    Add_Float32_Update(&x2cModel.blocks.sguide.sorbit.bAdd50);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult49);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult50);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult51);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult52);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bSub12);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bSub13);
    Gain_Float32_Update(&x2cModel.blocks.sguide.sline.bGain24);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult83);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult84);
    Sqrt_Float32_Update(&x2cModel.blocks.sguide.sorbit.bdist);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd27);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd28);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult47);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult48);
    Atan2_Float32_Update(&x2cModel.blocks.sguide.sline.bAtan21);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sline.bSub33);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sline.bSub34);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sorbit.bSub38);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd25);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult53);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult54);
    Gain_Float32_Update(&x2cModel.blocks.sguide.sline.bGain25);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult85);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult86);
    Div_Float32_Update(&x2cModel.blocks.sguide.sorbit.bDiv17);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd26);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd29);
    Add_Float32_Update(&x2cModel.blocks.sguide.sline.bAdd49);
    Gain_Float32_Update(&x2cModel.blocks.sguide.sorbit.bGain26);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd30);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bSub14);
    Sqrt_Float32_Update(&x2cModel.blocks.sguide.sline.bSqrt1);
    Atan2_Float32_Update(&x2cModel.blocks.sguide.sorbit.bAtan22);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bDiv6);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bDiv7);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult55);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sline.bMult87);
    Add_Float32_Update(&x2cModel.blocks.sguide.sorbit.bAdd51);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bDiv8);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sline.bSub35);
    Mult_Float32_Update(&x2cModel.blocks.sguide.sorbit.bMult90);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bgate);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sguide.bh_path);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bK1);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bK2);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sguide.bh_c);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult56);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult57);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult58);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult59);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bMult60);
    Sub_Float32_Update(&x2cModel.blocks.slon.bSub41);
    Sub_Float32_Update(&x2cModel.blocks.slon.bSub44);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd31);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bAdd32);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bSub15);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bSub16);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sy.bSub17);
    PILimit_Float32_Update(&x2cModel.blocks.slon.balt_pi);
    Saturation_Float32_Update(&x2cModel.blocks.slon.bh_err_sat);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult63);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult64);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult65);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult66);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bSub18);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bSub19);
    Gain_Float32_Update(&x2cModel.blocks.slon.bGain31);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd35);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd36);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult61);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult62);
    Add_Float32_Update(&x2cModel.blocks.slon.bAdd54);
    Sub_Float32_Update(&x2cModel.blocks.slon.bSub45);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd33);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult67);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult68);
    PILimit_Float32_Update(&x2cModel.blocks.slon.bB_pi);
    PILimit_Float32_Update(&x2cModel.blocks.slon.bE_pi);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd34);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd37);
    AutoSwitch_Float32_Update(&x2cModel.blocks.slon.bdelta_t);
    AutoSwitch_Float32_Update(&x2cModel.blocks.slon.btheta_c);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd38);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bSub20);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bDiv10);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bDiv9);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult69);
    Div_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bDiv11);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bgate);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bK1);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bK2);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult70);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult71);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult72);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult73);
    Mult_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bMult74);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd39);
    Add_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bAdd40);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bSub21);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bSub22);
    Sub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.sz.bSub23);
    uSub_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.bphi);
    Saturation_Float32_Update(&x2cModel.blocks.sest.sekf.smeas.btheta);
    Cos_Float32_Update(&x2cModel.blocks.sest.sgps.bCos5);
    Sin_Float32_Update(&x2cModel.blocks.sest.sgps.bSin5);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.bphi);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.btheta);
    Div_Float32_Update(&x2cModel.blocks.sest.sgps.bDiv12);
    Sub_Float32_Update(&x2cModel.blocks.slon.bSub46);
    Div_Float32_Update(&x2cModel.blocks.sest.sgps.bDiv13);
    Gain_Float32_Update(&x2cModel.blocks.slon.bGain32);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bGain17);
    Sub_Float32_Update(&x2cModel.blocks.slon.bSub47);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bGain18);
    Saturation_Float32_Update(&x2cModel.blocks.slon.bdelta_e);
    uAdd_Float32_Update(&x2cModel.blocks.sest.sgps.bchi_pred);
    uSub_Float32_Update(&x2cModel.blocks.sest.sgps.buSub1);
    Gain_Float32_Update(&x2cModel.blocks.sest.sgps.bGain21);
    uAdd_Float32_Update(&x2cModel.blocks.sest.sgps.bchi_corr);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sgps.bAutoSwitch1);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sest.sgps.bchi);
    AutoSwitch_Float32_Update(&x2cModel.blocks.ssel.bchi);
    uSub_Float32_Update(&x2cModel.blocks.sguide.sline.buSub3);
    uSub_Float32_Update(&x2cModel.blocks.sguide.sorbit.buSub4);
    uSub_Float32_Update(&x2cModel.blocks.sguide.buSub6);
    Sub_Float32_Update(&x2cModel.blocks.sguide.sline.bSub32);
    Add_Float32_Update(&x2cModel.blocks.sguide.sorbit.bAdd52);
    uSub_Float32_Update(&x2cModel.blocks.sguide.sorbit.bchi_err);
    uSub_Float32_Update(&x2cModel.blocks.sguide.buSub5);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sguide.bchi_err_path);
    AutoSwitch_Float32_Update(&x2cModel.blocks.sguide.bchi_err);
    uAdd_Float32_Update(&x2cModel.blocks.sguide.bchi_c);
    PILimit_Float32_Update(&x2cModel.blocks.slat.bcourse_pi);
    Add_Float32_Update(&x2cModel.blocks.slat.bAdd53);
    Saturation_Float32_Update(&x2cModel.blocks.slat.bphi_c);
    Sub_Float32_Update(&x2cModel.blocks.slat.bSub39);
    Gain_Float32_Update(&x2cModel.blocks.slat.bGain28);
    Sub_Float32_Update(&x2cModel.blocks.slat.bSub40);
    Saturation_Float32_Update(&x2cModel.blocks.slat.bdelta_a);
    Scope_Main_Update(&x2cScope);
}

