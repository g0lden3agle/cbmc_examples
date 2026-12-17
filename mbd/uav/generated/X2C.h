/**
 * @file
 * @brief Generated model file.
 * 
 * Date:  2026-12-16 21:23
 * 
 * X2C-Version: 6.6.4297
 * X2C-Edition: Free
 */
/* This file is part of X2C. web: x2c.lcm.at                                                                          */

/* Model: uav_ctrl                                                                                                    */
/* Date:  2026-12-16 21:23                                                                                            */

/* X2C-Version: 6.6.4297                                                                                              */
/* X2C-Edition: Free                                                                                                  */

#ifndef X2C_H
#define X2C_H

#ifdef __cplusplus
extern "C" {
#endif

/**********************************************************************************************************************/
/**     Includes                                                                                                     **/
/**********************************************************************************************************************/
/* Common includes                                                                                                    */
#include "Constant_Bool.h"
#include "TF1_Float32.h"
#include "Mult_Float32.h"
#include "Gain_Float32.h"
#include "uAdd_Float32.h"
#include "Asin_Float32.h"
#include "Constant_Float32.h"
#include "Maximum_Float32.h"
#include "PILimit_Float32.h"
#include "Sin_Float32.h"
#include "Div_Float32.h"
#include "LoopBreaker_Float32.h"
#include "Add_Float32.h"
#include "Abs_Float32.h"
#include "Saturation_Float32.h"
#include "Atan2_Float32.h"
#include "Sub_Float32.h"
#include "AutoSwitch_Float32.h"
#include "Cos_Float32.h"
#include "Negation_Float32.h"
#include "uSub_Float32.h"
#include "Sqrt_Float32.h"
#include "Scope_Main.h"
#include "CommonFcts.h"

/**********************************************************************************************************************/
/**     Defines                                                                                                      **/
/**********************************************************************************************************************/
#define FUNCTIONS \
    CONSTANT_BOOL_FUNCTIONS , \
    TF1_FLOAT32_FUNCTIONS , \
    MULT_FLOAT32_FUNCTIONS , \
    GAIN_FLOAT32_FUNCTIONS , \
    UADD_FLOAT32_FUNCTIONS , \
    ASIN_FLOAT32_FUNCTIONS , \
    CONSTANT_FLOAT32_FUNCTIONS , \
    MAXIMUM_FLOAT32_FUNCTIONS , \
    PILIMIT_FLOAT32_FUNCTIONS , \
    SIN_FLOAT32_FUNCTIONS , \
    DIV_FLOAT32_FUNCTIONS , \
    LOOPBREAKER_FLOAT32_FUNCTIONS , \
    ADD_FLOAT32_FUNCTIONS , \
    ABS_FLOAT32_FUNCTIONS , \
    SATURATION_FLOAT32_FUNCTIONS , \
    ATAN2_FLOAT32_FUNCTIONS , \
    SUB_FLOAT32_FUNCTIONS , \
    AUTOSWITCH_FLOAT32_FUNCTIONS , \
    COS_FLOAT32_FUNCTIONS , \
    NEGATION_FLOAT32_FUNCTIONS , \
    USUB_FLOAT32_FUNCTIONS , \
    SQRT_FLOAT32_FUNCTIONS , \
    SCOPE_MAIN_FUNCTIONS

#define PARAMETER_TABLE \
    { 1u, &x2cModel.blocks.sest.bGain1 } , \
    { 2u, &x2cModel.blocks.sest.bVa } , \
    { 3u, &x2cModel.blocks.sest.bVg } , \
    { 4u, &x2cModel.blocks.sest.bVg_a } , \
    { 5u, &x2cModel.blocks.sest.bVg_b } , \
    { 6u, &x2cModel.blocks.sest.bVg_mix } , \
    { 7u, &x2cModel.blocks.sest.bVg_z } , \
    { 8u, &x2cModel.blocks.sest.bc_1p0 } , \
    { 9u, &x2cModel.blocks.sest.sekf.bGain2 } , \
    { 10u, &x2cModel.blocks.sest.sekf.bNegation1 } , \
    { 11u, &x2cModel.blocks.sest.sekf.bNegation2 } , \
    { 12u, &x2cModel.blocks.sest.sekf.bP11_k } , \
    { 13u, &x2cModel.blocks.sest.sekf.bP11_z } , \
    { 14u, &x2cModel.blocks.sest.sekf.bP12_k } , \
    { 15u, &x2cModel.blocks.sest.sekf.bP12_z } , \
    { 16u, &x2cModel.blocks.sest.sekf.bP22_k } , \
    { 17u, &x2cModel.blocks.sest.sekf.bP22_z } , \
    { 18u, &x2cModel.blocks.sest.sekf.bSaturation1 } , \
    { 19u, &x2cModel.blocks.sest.sekf.bc_0p0 } , \
    { 20u, &x2cModel.blocks.sest.sekf.bc_0p030461741978670857 } , \
    { 21u, &x2cModel.blocks.sest.sekf.bc_1p0 } , \
    { 22u, &x2cModel.blocks.sest.sekf.bfirst } , \
    { 23u, &x2cModel.blocks.sest.sekf.smeas.bAdd17 } , \
    { 24u, &x2cModel.blocks.sest.sekf.smeas.bAdd18 } , \
    { 25u, &x2cModel.blocks.sest.sekf.smeas.bAdd19 } , \
    { 26u, &x2cModel.blocks.sest.sekf.smeas.bAdd20 } , \
    { 27u, &x2cModel.blocks.sest.sekf.smeas.bCos3 } , \
    { 28u, &x2cModel.blocks.sest.sekf.smeas.bCos4 } , \
    { 29u, &x2cModel.blocks.sest.sekf.smeas.bGain11 } , \
    { 30u, &x2cModel.blocks.sest.sekf.smeas.bGain12 } , \
    { 31u, &x2cModel.blocks.sest.sekf.smeas.bGain13 } , \
    { 32u, &x2cModel.blocks.sest.sekf.smeas.bGain14 } , \
    { 33u, &x2cModel.blocks.sest.sekf.smeas.bGain15 } , \
    { 34u, &x2cModel.blocks.sest.sekf.smeas.bGain16 } , \
    { 35u, &x2cModel.blocks.sest.sekf.smeas.bMult21 } , \
    { 36u, &x2cModel.blocks.sest.sekf.smeas.bMult22 } , \
    { 37u, &x2cModel.blocks.sest.sekf.smeas.bMult23 } , \
    { 38u, &x2cModel.blocks.sest.sekf.smeas.bMult24 } , \
    { 39u, &x2cModel.blocks.sest.sekf.smeas.bMult25 } , \
    { 40u, &x2cModel.blocks.sest.sekf.smeas.bMult26 } , \
    { 41u, &x2cModel.blocks.sest.sekf.smeas.bMult27 } , \
    { 42u, &x2cModel.blocks.sest.sekf.smeas.bMult28 } , \
    { 43u, &x2cModel.blocks.sest.sekf.smeas.bMult29 } , \
    { 44u, &x2cModel.blocks.sest.sekf.smeas.bMult30 } , \
    { 45u, &x2cModel.blocks.sest.sekf.smeas.bMult31 } , \
    { 46u, &x2cModel.blocks.sest.sekf.smeas.bMult32 } , \
    { 47u, &x2cModel.blocks.sest.sekf.smeas.bMult33 } , \
    { 48u, &x2cModel.blocks.sest.sekf.smeas.bMult34 } , \
    { 49u, &x2cModel.blocks.sest.sekf.smeas.bMult35 } , \
    { 50u, &x2cModel.blocks.sest.sekf.smeas.bMult36 } , \
    { 51u, &x2cModel.blocks.sest.sekf.smeas.bNegation4 } , \
    { 52u, &x2cModel.blocks.sest.sekf.smeas.bNegation5 } , \
    { 53u, &x2cModel.blocks.sest.sekf.smeas.bNegation6 } , \
    { 54u, &x2cModel.blocks.sest.sekf.smeas.bSin3 } , \
    { 55u, &x2cModel.blocks.sest.sekf.smeas.bSin4 } , \
    { 56u, &x2cModel.blocks.sest.sekf.smeas.bSub3 } , \
    { 57u, &x2cModel.blocks.sest.sekf.smeas.bSub4 } , \
    { 58u, &x2cModel.blocks.sest.sekf.smeas.bSub5 } , \
    { 59u, &x2cModel.blocks.sest.sekf.smeas.bSub6 } , \
    { 60u, &x2cModel.blocks.sest.sekf.smeas.bc_0p0 } , \
    { 61u, &x2cModel.blocks.sest.sekf.smeas.bc_9p81 } , \
    { 62u, &x2cModel.blocks.sest.sekf.smeas.bphi } , \
    { 63u, &x2cModel.blocks.sest.sekf.smeas.btheta } , \
    { 64u, &x2cModel.blocks.sest.sekf.smeas.sx.bAdd21 } , \
    { 65u, &x2cModel.blocks.sest.sekf.smeas.sx.bAdd22 } , \
    { 66u, &x2cModel.blocks.sest.sekf.smeas.sx.bAdd23 } , \
    { 67u, &x2cModel.blocks.sest.sekf.smeas.sx.bAdd24 } , \
    { 68u, &x2cModel.blocks.sest.sekf.smeas.sx.bDiv3 } , \
    { 69u, &x2cModel.blocks.sest.sekf.smeas.sx.bDiv4 } , \
    { 70u, &x2cModel.blocks.sest.sekf.smeas.sx.bDiv5 } , \
    { 71u, &x2cModel.blocks.sest.sekf.smeas.sx.bK1 } , \
    { 72u, &x2cModel.blocks.sest.sekf.smeas.sx.bK2 } , \
    { 73u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult37 } , \
    { 74u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult38 } , \
    { 75u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult39 } , \
    { 76u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult40 } , \
    { 77u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult41 } , \
    { 78u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult42 } , \
    { 79u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult43 } , \
    { 80u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult44 } , \
    { 81u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult45 } , \
    { 82u, &x2cModel.blocks.sest.sekf.smeas.sx.bMult46 } , \
    { 83u, &x2cModel.blocks.sest.sekf.smeas.sx.bSub10 } , \
    { 84u, &x2cModel.blocks.sest.sekf.smeas.sx.bSub11 } , \
    { 85u, &x2cModel.blocks.sest.sekf.smeas.sx.bSub7 } , \
    { 86u, &x2cModel.blocks.sest.sekf.smeas.sx.bSub8 } , \
    { 87u, &x2cModel.blocks.sest.sekf.smeas.sx.bSub9 } , \
    { 88u, &x2cModel.blocks.sest.sekf.smeas.sx.bc_0p0 } , \
    { 89u, &x2cModel.blocks.sest.sekf.smeas.sx.bc_0p5 } , \
    { 90u, &x2cModel.blocks.sest.sekf.smeas.sx.bc_3p84 } , \
    { 91u, &x2cModel.blocks.sest.sekf.smeas.sx.bgate } , \
    { 92u, &x2cModel.blocks.sest.sekf.smeas.sy.bAdd25 } , \
    { 93u, &x2cModel.blocks.sest.sekf.smeas.sy.bAdd26 } , \
    { 94u, &x2cModel.blocks.sest.sekf.smeas.sy.bAdd27 } , \
    { 95u, &x2cModel.blocks.sest.sekf.smeas.sy.bAdd28 } , \
    { 96u, &x2cModel.blocks.sest.sekf.smeas.sy.bAdd29 } , \
    { 97u, &x2cModel.blocks.sest.sekf.smeas.sy.bAdd30 } , \
    { 98u, &x2cModel.blocks.sest.sekf.smeas.sy.bAdd31 } , \
    { 99u, &x2cModel.blocks.sest.sekf.smeas.sy.bAdd32 } , \
    { 100u, &x2cModel.blocks.sest.sekf.smeas.sy.bDiv6 } , \
    { 101u, &x2cModel.blocks.sest.sekf.smeas.sy.bDiv7 } , \
    { 102u, &x2cModel.blocks.sest.sekf.smeas.sy.bDiv8 } , \
    { 103u, &x2cModel.blocks.sest.sekf.smeas.sy.bK1 } , \
    { 104u, &x2cModel.blocks.sest.sekf.smeas.sy.bK2 } , \
    { 105u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult47 } , \
    { 106u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult48 } , \
    { 107u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult49 } , \
    { 108u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult50 } , \
    { 109u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult51 } , \
    { 110u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult52 } , \
    { 111u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult53 } , \
    { 112u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult54 } , \
    { 113u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult55 } , \
    { 114u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult56 } , \
    { 115u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult57 } , \
    { 116u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult58 } , \
    { 117u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult59 } , \
    { 118u, &x2cModel.blocks.sest.sekf.smeas.sy.bMult60 } , \
    { 119u, &x2cModel.blocks.sest.sekf.smeas.sy.bSub12 } , \
    { 120u, &x2cModel.blocks.sest.sekf.smeas.sy.bSub13 } , \
    { 121u, &x2cModel.blocks.sest.sekf.smeas.sy.bSub14 } , \
    { 122u, &x2cModel.blocks.sest.sekf.smeas.sy.bSub15 } , \
    { 123u, &x2cModel.blocks.sest.sekf.smeas.sy.bSub16 } , \
    { 124u, &x2cModel.blocks.sest.sekf.smeas.sy.bSub17 } , \
    { 125u, &x2cModel.blocks.sest.sekf.smeas.sy.bc_0p0 } , \
    { 126u, &x2cModel.blocks.sest.sekf.smeas.sy.bc_3p84 } , \
    { 127u, &x2cModel.blocks.sest.sekf.smeas.sy.bc_8p0 } , \
    { 128u, &x2cModel.blocks.sest.sekf.smeas.sy.bgate } , \
    { 129u, &x2cModel.blocks.sest.sekf.smeas.sz.bAdd33 } , \
    { 130u, &x2cModel.blocks.sest.sekf.smeas.sz.bAdd34 } , \
    { 131u, &x2cModel.blocks.sest.sekf.smeas.sz.bAdd35 } , \
    { 132u, &x2cModel.blocks.sest.sekf.smeas.sz.bAdd36 } , \
    { 133u, &x2cModel.blocks.sest.sekf.smeas.sz.bAdd37 } , \
    { 134u, &x2cModel.blocks.sest.sekf.smeas.sz.bAdd38 } , \
    { 135u, &x2cModel.blocks.sest.sekf.smeas.sz.bAdd39 } , \
    { 136u, &x2cModel.blocks.sest.sekf.smeas.sz.bAdd40 } , \
    { 137u, &x2cModel.blocks.sest.sekf.smeas.sz.bDiv10 } , \
    { 138u, &x2cModel.blocks.sest.sekf.smeas.sz.bDiv11 } , \
    { 139u, &x2cModel.blocks.sest.sekf.smeas.sz.bDiv9 } , \
    { 140u, &x2cModel.blocks.sest.sekf.smeas.sz.bK1 } , \
    { 141u, &x2cModel.blocks.sest.sekf.smeas.sz.bK2 } , \
    { 142u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult61 } , \
    { 143u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult62 } , \
    { 144u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult63 } , \
    { 145u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult64 } , \
    { 146u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult65 } , \
    { 147u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult66 } , \
    { 148u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult67 } , \
    { 149u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult68 } , \
    { 150u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult69 } , \
    { 151u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult70 } , \
    { 152u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult71 } , \
    { 153u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult72 } , \
    { 154u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult73 } , \
    { 155u, &x2cModel.blocks.sest.sekf.smeas.sz.bMult74 } , \
    { 156u, &x2cModel.blocks.sest.sekf.smeas.sz.bSub18 } , \
    { 157u, &x2cModel.blocks.sest.sekf.smeas.sz.bSub19 } , \
    { 158u, &x2cModel.blocks.sest.sekf.smeas.sz.bSub20 } , \
    { 159u, &x2cModel.blocks.sest.sekf.smeas.sz.bSub21 } , \
    { 160u, &x2cModel.blocks.sest.sekf.smeas.sz.bSub22 } , \
    { 161u, &x2cModel.blocks.sest.sekf.smeas.sz.bSub23 } , \
    { 162u, &x2cModel.blocks.sest.sekf.smeas.sz.bc_0p0 } , \
    { 163u, &x2cModel.blocks.sest.sekf.smeas.sz.bc_0p5 } , \
    { 164u, &x2cModel.blocks.sest.sekf.smeas.sz.bc_3p84 } , \
    { 165u, &x2cModel.blocks.sest.sekf.smeas.sz.bgate } , \
    { 166u, &x2cModel.blocks.sest.sekf.bone } , \
    { 167u, &x2cModel.blocks.sest.sekf.bphi_acc0 } , \
    { 168u, &x2cModel.blocks.sest.sekf.bphi_k } , \
    { 169u, &x2cModel.blocks.sest.sekf.bphi_z } , \
    { 170u, &x2cModel.blocks.sest.sekf.sprop.bAdd1 } , \
    { 171u, &x2cModel.blocks.sest.sekf.sprop.bAdd10 } , \
    { 172u, &x2cModel.blocks.sest.sekf.sprop.bAdd11 } , \
    { 173u, &x2cModel.blocks.sest.sekf.sprop.bAdd12 } , \
    { 174u, &x2cModel.blocks.sest.sekf.sprop.bAdd13 } , \
    { 175u, &x2cModel.blocks.sest.sekf.sprop.bAdd14 } , \
    { 176u, &x2cModel.blocks.sest.sekf.sprop.bAdd15 } , \
    { 177u, &x2cModel.blocks.sest.sekf.sprop.bAdd16 } , \
    { 178u, &x2cModel.blocks.sest.sekf.sprop.bAdd2 } , \
    { 179u, &x2cModel.blocks.sest.sekf.sprop.bAdd3 } , \
    { 180u, &x2cModel.blocks.sest.sekf.sprop.bAdd4 } , \
    { 181u, &x2cModel.blocks.sest.sekf.sprop.bAdd5 } , \
    { 182u, &x2cModel.blocks.sest.sekf.sprop.bAdd6 } , \
    { 183u, &x2cModel.blocks.sest.sekf.sprop.bAdd7 } , \
    { 184u, &x2cModel.blocks.sest.sekf.sprop.bAdd8 } , \
    { 185u, &x2cModel.blocks.sest.sekf.sprop.bAdd9 } , \
    { 186u, &x2cModel.blocks.sest.sekf.sprop.bCos1 } , \
    { 187u, &x2cModel.blocks.sest.sekf.sprop.bCos2 } , \
    { 188u, &x2cModel.blocks.sest.sekf.sprop.bDiv1 } , \
    { 189u, &x2cModel.blocks.sest.sekf.sprop.bDiv2 } , \
    { 190u, &x2cModel.blocks.sest.sekf.sprop.bGain10 } , \
    { 191u, &x2cModel.blocks.sest.sekf.sprop.bGain3 } , \
    { 192u, &x2cModel.blocks.sest.sekf.sprop.bGain4 } , \
    { 193u, &x2cModel.blocks.sest.sekf.sprop.bGain5 } , \
    { 194u, &x2cModel.blocks.sest.sekf.sprop.bGain6 } , \
    { 195u, &x2cModel.blocks.sest.sekf.sprop.bGain7 } , \
    { 196u, &x2cModel.blocks.sest.sekf.sprop.bGain8 } , \
    { 197u, &x2cModel.blocks.sest.sekf.sprop.bGain9 } , \
    { 198u, &x2cModel.blocks.sest.sekf.sprop.bMult1 } , \
    { 199u, &x2cModel.blocks.sest.sekf.sprop.bMult10 } , \
    { 200u, &x2cModel.blocks.sest.sekf.sprop.bMult11 } , \
    { 201u, &x2cModel.blocks.sest.sekf.sprop.bMult12 } , \
    { 202u, &x2cModel.blocks.sest.sekf.sprop.bMult13 } , \
    { 203u, &x2cModel.blocks.sest.sekf.sprop.bMult14 } , \
    { 204u, &x2cModel.blocks.sest.sekf.sprop.bMult15 } , \
    { 205u, &x2cModel.blocks.sest.sekf.sprop.bMult16 } , \
    { 206u, &x2cModel.blocks.sest.sekf.sprop.bMult17 } , \
    { 207u, &x2cModel.blocks.sest.sekf.sprop.bMult18 } , \
    { 208u, &x2cModel.blocks.sest.sekf.sprop.bMult19 } , \
    { 209u, &x2cModel.blocks.sest.sekf.sprop.bMult2 } , \
    { 210u, &x2cModel.blocks.sest.sekf.sprop.bMult20 } , \
    { 211u, &x2cModel.blocks.sest.sekf.sprop.bMult3 } , \
    { 212u, &x2cModel.blocks.sest.sekf.sprop.bMult4 } , \
    { 213u, &x2cModel.blocks.sest.sekf.sprop.bMult5 } , \
    { 214u, &x2cModel.blocks.sest.sekf.sprop.bMult6 } , \
    { 215u, &x2cModel.blocks.sest.sekf.sprop.bMult7 } , \
    { 216u, &x2cModel.blocks.sest.sekf.sprop.bMult8 } , \
    { 217u, &x2cModel.blocks.sest.sekf.sprop.bMult9 } , \
    { 218u, &x2cModel.blocks.sest.sekf.sprop.bNegation3 } , \
    { 219u, &x2cModel.blocks.sest.sekf.sprop.bSin1 } , \
    { 220u, &x2cModel.blocks.sest.sekf.sprop.bSin2 } , \
    { 221u, &x2cModel.blocks.sest.sekf.sprop.bSub1 } , \
    { 222u, &x2cModel.blocks.sest.sekf.sprop.bSub2 } , \
    { 223u, &x2cModel.blocks.sest.sekf.sprop.bc_1em06 } , \
    { 224u, &x2cModel.blocks.sest.sekf.sprop.bc_1p0 } , \
    { 225u, &x2cModel.blocks.sest.sekf.sprop.bc_6p148034394395376em06 } , \
    { 226u, &x2cModel.blocks.sest.sekf.bstarted } , \
    { 227u, &x2cModel.blocks.sest.sekf.btheta_acc0 } , \
    { 228u, &x2cModel.blocks.sest.sekf.btheta_k } , \
    { 229u, &x2cModel.blocks.sest.sekf.btheta_z } , \
    { 230u, &x2cModel.blocks.sest.bfirst } , \
    { 231u, &x2cModel.blocks.sest.sgps.bAbs1 } , \
    { 232u, &x2cModel.blocks.sest.sgps.bAbs2 } , \
    { 233u, &x2cModel.blocks.sest.sgps.bAbs3 } , \
    { 234u, &x2cModel.blocks.sest.sgps.bAdd41 } , \
    { 235u, &x2cModel.blocks.sest.sgps.bAdd42 } , \
    { 236u, &x2cModel.blocks.sest.sgps.bAdd43 } , \
    { 237u, &x2cModel.blocks.sest.sgps.bAdd44 } , \
    { 238u, &x2cModel.blocks.sest.sgps.bAdd45 } , \
    { 239u, &x2cModel.blocks.sest.sgps.bAdd46 } , \
    { 240u, &x2cModel.blocks.sest.sgps.bAutoSwitch1 } , \
    { 241u, &x2cModel.blocks.sest.sgps.bAutoSwitch2 } , \
    { 242u, &x2cModel.blocks.sest.sgps.bAutoSwitch3 } , \
    { 243u, &x2cModel.blocks.sest.sgps.bCos5 } , \
    { 244u, &x2cModel.blocks.sest.sgps.bCos6 } , \
    { 245u, &x2cModel.blocks.sest.sgps.bDiv12 } , \
    { 246u, &x2cModel.blocks.sest.sgps.bDiv13 } , \
    { 247u, &x2cModel.blocks.sest.sgps.bGain17 } , \
    { 248u, &x2cModel.blocks.sest.sgps.bGain18 } , \
    { 249u, &x2cModel.blocks.sest.sgps.bGain19 } , \
    { 250u, &x2cModel.blocks.sest.sgps.bGain20 } , \
    { 251u, &x2cModel.blocks.sest.sgps.bGain21 } , \
    { 252u, &x2cModel.blocks.sest.sgps.bGain22 } , \
    { 253u, &x2cModel.blocks.sest.sgps.bGain23 } , \
    { 254u, &x2cModel.blocks.sest.sgps.bMult75 } , \
    { 255u, &x2cModel.blocks.sest.sgps.bMult76 } , \
    { 256u, &x2cModel.blocks.sest.sgps.bSin5 } , \
    { 257u, &x2cModel.blocks.sest.sgps.bSin6 } , \
    { 258u, &x2cModel.blocks.sest.sgps.bSub24 } , \
    { 259u, &x2cModel.blocks.sest.sgps.bSub25 } , \
    { 260u, &x2cModel.blocks.sest.sgps.bSub26 } , \
    { 261u, &x2cModel.blocks.sest.sgps.bSub27 } , \
    { 262u, &x2cModel.blocks.sest.sgps.bSub28 } , \
    { 263u, &x2cModel.blocks.sest.sgps.bVg_safe } , \
    { 264u, &x2cModel.blocks.sest.sgps.bc_0p0 } , \
    { 265u, &x2cModel.blocks.sest.sgps.bc_1p0 } , \
    { 266u, &x2cModel.blocks.sest.sgps.bc_5p0 } , \
    { 267u, &x2cModel.blocks.sest.sgps.bchi } , \
    { 268u, &x2cModel.blocks.sest.sgps.bchi_corr } , \
    { 269u, &x2cModel.blocks.sest.sgps.bchi_pred } , \
    { 270u, &x2cModel.blocks.sest.sgps.bchi_z } , \
    { 271u, &x2cModel.blocks.sest.sgps.bfirst } , \
    { 272u, &x2cModel.blocks.sest.sgps.bgps_chi_z } , \
    { 273u, &x2cModel.blocks.sest.sgps.bgps_chi_z_in } , \
    { 274u, &x2cModel.blocks.sest.sgps.bgps_e_z } , \
    { 275u, &x2cModel.blocks.sest.sgps.bgps_e_z_in } , \
    { 276u, &x2cModel.blocks.sest.sgps.bgps_n_z } , \
    { 277u, &x2cModel.blocks.sest.sgps.bgps_n_z_in } , \
    { 278u, &x2cModel.blocks.sest.sgps.bnew_fix } , \
    { 279u, &x2cModel.blocks.sest.sgps.bone } , \
    { 280u, &x2cModel.blocks.sest.sgps.bpe } , \
    { 281u, &x2cModel.blocks.sest.sgps.bpe_z } , \
    { 282u, &x2cModel.blocks.sest.sgps.bpn } , \
    { 283u, &x2cModel.blocks.sest.sgps.bpn_z } , \
    { 284u, &x2cModel.blocks.sest.sgps.bstarted } , \
    { 285u, &x2cModel.blocks.sest.sgps.buSub1 } , \
    { 286u, &x2cModel.blocks.sest.sgps.buSub2 } , \
    { 287u, &x2cModel.blocks.sest.bh } , \
    { 288u, &x2cModel.blocks.sest.bone } , \
    { 289u, &x2cModel.blocks.sest.bp } , \
    { 290u, &x2cModel.blocks.sest.bp_a } , \
    { 291u, &x2cModel.blocks.sest.bp_b } , \
    { 292u, &x2cModel.blocks.sest.bp_mix } , \
    { 293u, &x2cModel.blocks.sest.bp_z } , \
    { 294u, &x2cModel.blocks.sest.bpd } , \
    { 295u, &x2cModel.blocks.sest.bpd_a } , \
    { 296u, &x2cModel.blocks.sest.bpd_b } , \
    { 297u, &x2cModel.blocks.sest.bpd_mix } , \
    { 298u, &x2cModel.blocks.sest.bpd_z } , \
    { 299u, &x2cModel.blocks.sest.bps } , \
    { 300u, &x2cModel.blocks.sest.bps_a } , \
    { 301u, &x2cModel.blocks.sest.bps_b } , \
    { 302u, &x2cModel.blocks.sest.bps_mix } , \
    { 303u, &x2cModel.blocks.sest.bps_z } , \
    { 304u, &x2cModel.blocks.sest.bq } , \
    { 305u, &x2cModel.blocks.sest.bq_a } , \
    { 306u, &x2cModel.blocks.sest.bq_b } , \
    { 307u, &x2cModel.blocks.sest.bq_mix } , \
    { 308u, &x2cModel.blocks.sest.bq_z } , \
    { 309u, &x2cModel.blocks.sest.br } , \
    { 310u, &x2cModel.blocks.sest.br_a } , \
    { 311u, &x2cModel.blocks.sest.br_b } , \
    { 312u, &x2cModel.blocks.sest.br_mix } , \
    { 313u, &x2cModel.blocks.sest.br_z } , \
    { 314u, &x2cModel.blocks.sest.bstarted } , \
    { 315u, &x2cModel.blocks.sguide.bc_0p0 } , \
    { 316u, &x2cModel.blocks.sguide.bchi_c } , \
    { 317u, &x2cModel.blocks.sguide.bchi_err } , \
    { 318u, &x2cModel.blocks.sguide.bchi_err_path } , \
    { 319u, &x2cModel.blocks.sguide.bh_c } , \
    { 320u, &x2cModel.blocks.sguide.bh_path } , \
    { 321u, &x2cModel.blocks.sguide.sline.bAdd47 } , \
    { 322u, &x2cModel.blocks.sguide.sline.bAdd48 } , \
    { 323u, &x2cModel.blocks.sguide.sline.bAdd49 } , \
    { 324u, &x2cModel.blocks.sguide.sline.bAtan21 } , \
    { 325u, &x2cModel.blocks.sguide.sline.bCos7 } , \
    { 326u, &x2cModel.blocks.sguide.sline.bDiv14 } , \
    { 327u, &x2cModel.blocks.sguide.sline.bDiv15 } , \
    { 328u, &x2cModel.blocks.sguide.sline.bDiv16 } , \
    { 329u, &x2cModel.blocks.sguide.sline.bGain24 } , \
    { 330u, &x2cModel.blocks.sguide.sline.bGain25 } , \
    { 331u, &x2cModel.blocks.sguide.sline.bMult77 } , \
    { 332u, &x2cModel.blocks.sguide.sline.bMult78 } , \
    { 333u, &x2cModel.blocks.sguide.sline.bMult79 } , \
    { 334u, &x2cModel.blocks.sguide.sline.bMult80 } , \
    { 335u, &x2cModel.blocks.sguide.sline.bMult81 } , \
    { 336u, &x2cModel.blocks.sguide.sline.bMult82 } , \
    { 337u, &x2cModel.blocks.sguide.sline.bMult83 } , \
    { 338u, &x2cModel.blocks.sguide.sline.bMult84 } , \
    { 339u, &x2cModel.blocks.sguide.sline.bMult85 } , \
    { 340u, &x2cModel.blocks.sguide.sline.bMult86 } , \
    { 341u, &x2cModel.blocks.sguide.sline.bMult87 } , \
    { 342u, &x2cModel.blocks.sguide.sline.bNegation7 } , \
    { 343u, &x2cModel.blocks.sguide.sline.bNegation8 } , \
    { 344u, &x2cModel.blocks.sguide.sline.bSin7 } , \
    { 345u, &x2cModel.blocks.sguide.sline.bSqrt1 } , \
    { 346u, &x2cModel.blocks.sguide.sline.bSub29 } , \
    { 347u, &x2cModel.blocks.sguide.sline.bSub30 } , \
    { 348u, &x2cModel.blocks.sguide.sline.bSub31 } , \
    { 349u, &x2cModel.blocks.sguide.sline.bSub32 } , \
    { 350u, &x2cModel.blocks.sguide.sline.bSub33 } , \
    { 351u, &x2cModel.blocks.sguide.sline.bSub34 } , \
    { 352u, &x2cModel.blocks.sguide.sline.bSub35 } , \
    { 353u, &x2cModel.blocks.sguide.sline.bc_1p0 } , \
    { 354u, &x2cModel.blocks.sguide.sline.bchi_q } , \
    { 355u, &x2cModel.blocks.sguide.sline.bqne } , \
    { 356u, &x2cModel.blocks.sguide.sline.buSub3 } , \
    { 357u, &x2cModel.blocks.sguide.sorbit.bAdd50 } , \
    { 358u, &x2cModel.blocks.sguide.sorbit.bAdd51 } , \
    { 359u, &x2cModel.blocks.sguide.sorbit.bAdd52 } , \
    { 360u, &x2cModel.blocks.sguide.sorbit.bAtan22 } , \
    { 361u, &x2cModel.blocks.sguide.sorbit.bAtan23 } , \
    { 362u, &x2cModel.blocks.sguide.sorbit.bDiv17 } , \
    { 363u, &x2cModel.blocks.sguide.sorbit.bDiv18 } , \
    { 364u, &x2cModel.blocks.sguide.sorbit.bGain26 } , \
    { 365u, &x2cModel.blocks.sguide.sorbit.bGain27 } , \
    { 366u, &x2cModel.blocks.sguide.sorbit.bMult88 } , \
    { 367u, &x2cModel.blocks.sguide.sorbit.bMult89 } , \
    { 368u, &x2cModel.blocks.sguide.sorbit.bMult90 } , \
    { 369u, &x2cModel.blocks.sguide.sorbit.bMult91 } , \
    { 370u, &x2cModel.blocks.sguide.sorbit.bMult92 } , \
    { 371u, &x2cModel.blocks.sguide.sorbit.bNegation9 } , \
    { 372u, &x2cModel.blocks.sguide.sorbit.bSub36 } , \
    { 373u, &x2cModel.blocks.sguide.sorbit.bSub37 } , \
    { 374u, &x2cModel.blocks.sguide.sorbit.bSub38 } , \
    { 375u, &x2cModel.blocks.sguide.sorbit.bc_0p0 } , \
    { 376u, &x2cModel.blocks.sguide.sorbit.bc_1p0 } , \
    { 377u, &x2cModel.blocks.sguide.sorbit.bc_1p5707963267948966 } , \
    { 378u, &x2cModel.blocks.sguide.sorbit.bchi_err } , \
    { 379u, &x2cModel.blocks.sguide.sorbit.bdist } , \
    { 380u, &x2cModel.blocks.sguide.sorbit.buSub4 } , \
    { 381u, &x2cModel.blocks.sguide.sorbit.bvarphi } , \
    { 382u, &x2cModel.blocks.sguide.bphi_ff } , \
    { 383u, &x2cModel.blocks.sguide.bphi_ff_path } , \
    { 384u, &x2cModel.blocks.sguide.buSub5 } , \
    { 385u, &x2cModel.blocks.sguide.buSub6 } , \
    { 386u, &x2cModel.blocks.slat.bAdd53 } , \
    { 387u, &x2cModel.blocks.slat.bGain28 } , \
    { 388u, &x2cModel.blocks.slat.bGain29 } , \
    { 389u, &x2cModel.blocks.slat.bSub39 } , \
    { 390u, &x2cModel.blocks.slat.bSub40 } , \
    { 391u, &x2cModel.blocks.slat.bc_0p0 } , \
    { 392u, &x2cModel.blocks.slat.bc_0p7853981633974483 } , \
    { 393u, &x2cModel.blocks.slat.bc_m0p7853981633974483 } , \
    { 394u, &x2cModel.blocks.slat.bcourse_pi } , \
    { 395u, &x2cModel.blocks.slat.bdelta_a } , \
    { 396u, &x2cModel.blocks.slat.bdelta_r } , \
    { 397u, &x2cModel.blocks.slat.benable } , \
    { 398u, &x2cModel.blocks.slat.bphi_c } , \
    { 399u, &x2cModel.blocks.slat.bwashout } , \
    { 400u, &x2cModel.blocks.slon.bAdd54 } , \
    { 401u, &x2cModel.blocks.slon.bB_pi } , \
    { 402u, &x2cModel.blocks.slon.bE_pi } , \
    { 403u, &x2cModel.blocks.slon.bGain30 } , \
    { 404u, &x2cModel.blocks.slon.bGain31 } , \
    { 405u, &x2cModel.blocks.slon.bGain32 } , \
    { 406u, &x2cModel.blocks.slon.bGain33 } , \
    { 407u, &x2cModel.blocks.slon.bMult93 } , \
    { 408u, &x2cModel.blocks.slon.bMult94 } , \
    { 409u, &x2cModel.blocks.slon.bSub41 } , \
    { 410u, &x2cModel.blocks.slon.bSub42 } , \
    { 411u, &x2cModel.blocks.slon.bSub43 } , \
    { 412u, &x2cModel.blocks.slon.bSub44 } , \
    { 413u, &x2cModel.blocks.slon.bSub45 } , \
    { 414u, &x2cModel.blocks.slon.bSub46 } , \
    { 415u, &x2cModel.blocks.slon.bSub47 } , \
    { 416u, &x2cModel.blocks.slon.bVa_pi } , \
    { 417u, &x2cModel.blocks.slon.balt_pi } , \
    { 418u, &x2cModel.blocks.slon.bc_0p0 } , \
    { 419u, &x2cModel.blocks.slon.bc_0p5235987755982988 } , \
    { 420u, &x2cModel.blocks.slon.bc_0p7735177207435225 } , \
    { 421u, &x2cModel.blocks.slon.bc_1p0 } , \
    { 422u, &x2cModel.blocks.slon.bc_m0p5235987755982988 } , \
    { 423u, &x2cModel.blocks.slon.bdelta_e } , \
    { 424u, &x2cModel.blocks.slon.bdelta_t } , \
    { 425u, &x2cModel.blocks.slon.benable } , \
    { 426u, &x2cModel.blocks.slon.bh_err_sat } , \
    { 427u, &x2cModel.blocks.slon.btheta_c } , \
    { 428u, &x2cModel.blocks.ssel.bVa } , \
    { 429u, &x2cModel.blocks.ssel.bVg } , \
    { 430u, &x2cModel.blocks.ssel.bchi } , \
    { 431u, &x2cModel.blocks.ssel.bh } , \
    { 432u, &x2cModel.blocks.ssel.bp } , \
    { 433u, &x2cModel.blocks.ssel.bpe } , \
    { 434u, &x2cModel.blocks.ssel.bphi } , \
    { 435u, &x2cModel.blocks.ssel.bpn } , \
    { 436u, &x2cModel.blocks.ssel.bq } , \
    { 437u, &x2cModel.blocks.ssel.br } , \
    { 438u, &x2cModel.blocks.ssel.btheta } , \
    { 500u, &x2cScope }

#define INPORT_PARAMID_TABLE \
    { 439u, 4u, &x2cModel.inports.baccel_x } , \
    { 440u, 4u, &x2cModel.inports.baccel_y } , \
    { 441u, 4u, &x2cModel.inports.baccel_z } , \
    { 442u, 4u, &x2cModel.inports.bcmd_Va } , \
    { 443u, 4u, &x2cModel.inports.bcmd_chi } , \
    { 444u, 4u, &x2cModel.inports.bcmd_h } , \
    { 445u, 4u, &x2cModel.inports.bdiff_pres } , \
    { 446u, 4u, &x2cModel.inports.bgps_Vg } , \
    { 447u, 4u, &x2cModel.inports.bgps_course } , \
    { 448u, 4u, &x2cModel.inports.bgps_e } , \
    { 449u, 4u, &x2cModel.inports.bgps_h } , \
    { 450u, 4u, &x2cModel.inports.bgps_n } , \
    { 451u, 4u, &x2cModel.inports.bgyro_x } , \
    { 452u, 4u, &x2cModel.inports.bgyro_y } , \
    { 453u, 4u, &x2cModel.inports.bgyro_z } , \
    { 454u, 4u, &x2cModel.inports.bmode_est } , \
    { 455u, 4u, &x2cModel.inports.bmode_guide } , \
    { 456u, 4u, &x2cModel.inports.bmode_lon } , \
    { 457u, 4u, &x2cModel.inports.bpath_c_d } , \
    { 458u, 4u, &x2cModel.inports.bpath_c_e } , \
    { 459u, 4u, &x2cModel.inports.bpath_c_n } , \
    { 460u, 4u, &x2cModel.inports.bpath_lambda } , \
    { 461u, 4u, &x2cModel.inports.bpath_q_d } , \
    { 462u, 4u, &x2cModel.inports.bpath_q_e } , \
    { 463u, 4u, &x2cModel.inports.bpath_q_n } , \
    { 464u, 4u, &x2cModel.inports.bpath_r_d } , \
    { 465u, 4u, &x2cModel.inports.bpath_r_e } , \
    { 466u, 4u, &x2cModel.inports.bpath_r_n } , \
    { 467u, 4u, &x2cModel.inports.bpath_rho } , \
    { 468u, 4u, &x2cModel.inports.bpath_type } , \
    { 469u, 4u, &x2cModel.inports.bstatic_pres } , \
    { 470u, 4u, &x2cModel.inports.btrue_Va } , \
    { 471u, 4u, &x2cModel.inports.btrue_Vg } , \
    { 472u, 4u, &x2cModel.inports.btrue_chi } , \
    { 473u, 4u, &x2cModel.inports.btrue_h } , \
    { 474u, 4u, &x2cModel.inports.btrue_p } , \
    { 475u, 4u, &x2cModel.inports.btrue_pe } , \
    { 476u, 4u, &x2cModel.inports.btrue_phi } , \
    { 477u, 4u, &x2cModel.inports.btrue_pn } , \
    { 478u, 4u, &x2cModel.inports.btrue_q } , \
    { 479u, 4u, &x2cModel.inports.btrue_r } , \
    { 480u, 4u, &x2cModel.inports.btrue_theta } 

#define OUTPORT_PARAMID_TABLE \
    { 481u, 4u, &x2cModel.outports.bo_delta_a } , \
    { 482u, 4u, &x2cModel.outports.bo_delta_e } , \
    { 483u, 4u, &x2cModel.outports.bo_delta_r } , \
    { 484u, 4u, &x2cModel.outports.bo_delta_t } , \
    { 485u, 4u, &x2cModel.outports.bo_est_Va } , \
    { 486u, 4u, &x2cModel.outports.bo_est_Vg } , \
    { 487u, 4u, &x2cModel.outports.bo_est_chi } , \
    { 488u, 4u, &x2cModel.outports.bo_est_h } , \
    { 489u, 4u, &x2cModel.outports.bo_est_p } , \
    { 490u, 4u, &x2cModel.outports.bo_est_pe } , \
    { 491u, 4u, &x2cModel.outports.bo_est_phi } , \
    { 492u, 4u, &x2cModel.outports.bo_est_pn } , \
    { 493u, 4u, &x2cModel.outports.bo_est_q } , \
    { 494u, 4u, &x2cModel.outports.bo_est_r } , \
    { 495u, 4u, &x2cModel.outports.bo_est_theta } , \
    { 496u, 4u, &x2cModel.outports.bo_ref_chi } , \
    { 497u, 4u, &x2cModel.outports.bo_ref_h } , \
    { 498u, 4u, &x2cModel.outports.bo_ref_phi } , \
    { 499u, 4u, &x2cModel.outports.bo_ref_theta } 


/**********************************************************************************************************************/
/**                                            Model structure definition                                            **/
/**********************************************************************************************************************/
struct X2cModel {
/*  Control Blocks                                                                                                    */
    struct {
/*      Sub-system est                                                                                                */
        struct {
/*          Sub-system ekf                                                                                            */
            struct {
/*              Sub-system meas                                                                                       */
                struct {
/*                  Sub-system x                                                                                      */
                    struct {
                        ADD_FLOAT32 bAdd21;
                        ADD_FLOAT32 bAdd22;
                        ADD_FLOAT32 bAdd23;
                        ADD_FLOAT32 bAdd24;
                        DIV_FLOAT32 bDiv3;
                        DIV_FLOAT32 bDiv4;
                        DIV_FLOAT32 bDiv5;
                        AUTOSWITCH_FLOAT32 bK1;
                        AUTOSWITCH_FLOAT32 bK2;
                        MULT_FLOAT32 bMult37;
                        MULT_FLOAT32 bMult38;
                        MULT_FLOAT32 bMult39;
                        MULT_FLOAT32 bMult40;
                        MULT_FLOAT32 bMult41;
                        MULT_FLOAT32 bMult42;
                        MULT_FLOAT32 bMult43;
                        MULT_FLOAT32 bMult44;
                        MULT_FLOAT32 bMult45;
                        MULT_FLOAT32 bMult46;
                        SUB_FLOAT32 bSub10;
                        SUB_FLOAT32 bSub11;
                        SUB_FLOAT32 bSub7;
                        SUB_FLOAT32 bSub8;
                        SUB_FLOAT32 bSub9;
                        CONSTANT_FLOAT32 bc_0p0;
                        CONSTANT_FLOAT32 bc_0p5;
                        CONSTANT_FLOAT32 bc_3p84;
                        SUB_FLOAT32 bgate;
                    } sx;
/*                  Sub-system y                                                                                      */
                    struct {
                        ADD_FLOAT32 bAdd25;
                        ADD_FLOAT32 bAdd26;
                        ADD_FLOAT32 bAdd27;
                        ADD_FLOAT32 bAdd28;
                        ADD_FLOAT32 bAdd29;
                        ADD_FLOAT32 bAdd30;
                        ADD_FLOAT32 bAdd31;
                        ADD_FLOAT32 bAdd32;
                        DIV_FLOAT32 bDiv6;
                        DIV_FLOAT32 bDiv7;
                        DIV_FLOAT32 bDiv8;
                        AUTOSWITCH_FLOAT32 bK1;
                        AUTOSWITCH_FLOAT32 bK2;
                        MULT_FLOAT32 bMult47;
                        MULT_FLOAT32 bMult48;
                        MULT_FLOAT32 bMult49;
                        MULT_FLOAT32 bMult50;
                        MULT_FLOAT32 bMult51;
                        MULT_FLOAT32 bMult52;
                        MULT_FLOAT32 bMult53;
                        MULT_FLOAT32 bMult54;
                        MULT_FLOAT32 bMult55;
                        MULT_FLOAT32 bMult56;
                        MULT_FLOAT32 bMult57;
                        MULT_FLOAT32 bMult58;
                        MULT_FLOAT32 bMult59;
                        MULT_FLOAT32 bMult60;
                        SUB_FLOAT32 bSub12;
                        SUB_FLOAT32 bSub13;
                        SUB_FLOAT32 bSub14;
                        SUB_FLOAT32 bSub15;
                        SUB_FLOAT32 bSub16;
                        SUB_FLOAT32 bSub17;
                        CONSTANT_FLOAT32 bc_0p0;
                        CONSTANT_FLOAT32 bc_3p84;
                        CONSTANT_FLOAT32 bc_8p0;
                        SUB_FLOAT32 bgate;
                    } sy;
/*                  Sub-system z                                                                                      */
                    struct {
                        ADD_FLOAT32 bAdd33;
                        ADD_FLOAT32 bAdd34;
                        ADD_FLOAT32 bAdd35;
                        ADD_FLOAT32 bAdd36;
                        ADD_FLOAT32 bAdd37;
                        ADD_FLOAT32 bAdd38;
                        ADD_FLOAT32 bAdd39;
                        ADD_FLOAT32 bAdd40;
                        DIV_FLOAT32 bDiv10;
                        DIV_FLOAT32 bDiv11;
                        DIV_FLOAT32 bDiv9;
                        AUTOSWITCH_FLOAT32 bK1;
                        AUTOSWITCH_FLOAT32 bK2;
                        MULT_FLOAT32 bMult61;
                        MULT_FLOAT32 bMult62;
                        MULT_FLOAT32 bMult63;
                        MULT_FLOAT32 bMult64;
                        MULT_FLOAT32 bMult65;
                        MULT_FLOAT32 bMult66;
                        MULT_FLOAT32 bMult67;
                        MULT_FLOAT32 bMult68;
                        MULT_FLOAT32 bMult69;
                        MULT_FLOAT32 bMult70;
                        MULT_FLOAT32 bMult71;
                        MULT_FLOAT32 bMult72;
                        MULT_FLOAT32 bMult73;
                        MULT_FLOAT32 bMult74;
                        SUB_FLOAT32 bSub18;
                        SUB_FLOAT32 bSub19;
                        SUB_FLOAT32 bSub20;
                        SUB_FLOAT32 bSub21;
                        SUB_FLOAT32 bSub22;
                        SUB_FLOAT32 bSub23;
                        CONSTANT_FLOAT32 bc_0p0;
                        CONSTANT_FLOAT32 bc_0p5;
                        CONSTANT_FLOAT32 bc_3p84;
                        SUB_FLOAT32 bgate;
                    } sz;
                    ADD_FLOAT32 bAdd17;
                    ADD_FLOAT32 bAdd18;
                    ADD_FLOAT32 bAdd19;
                    ADD_FLOAT32 bAdd20;
                    COS_FLOAT32 bCos3;
                    COS_FLOAT32 bCos4;
                    GAIN_FLOAT32 bGain11;
                    GAIN_FLOAT32 bGain12;
                    GAIN_FLOAT32 bGain13;
                    GAIN_FLOAT32 bGain14;
                    GAIN_FLOAT32 bGain15;
                    GAIN_FLOAT32 bGain16;
                    MULT_FLOAT32 bMult21;
                    MULT_FLOAT32 bMult22;
                    MULT_FLOAT32 bMult23;
                    MULT_FLOAT32 bMult24;
                    MULT_FLOAT32 bMult25;
                    MULT_FLOAT32 bMult26;
                    MULT_FLOAT32 bMult27;
                    MULT_FLOAT32 bMult28;
                    MULT_FLOAT32 bMult29;
                    MULT_FLOAT32 bMult30;
                    MULT_FLOAT32 bMult31;
                    MULT_FLOAT32 bMult32;
                    MULT_FLOAT32 bMult33;
                    MULT_FLOAT32 bMult34;
                    MULT_FLOAT32 bMult35;
                    MULT_FLOAT32 bMult36;
                    NEGATION_FLOAT32 bNegation4;
                    NEGATION_FLOAT32 bNegation5;
                    NEGATION_FLOAT32 bNegation6;
                    SIN_FLOAT32 bSin3;
                    SIN_FLOAT32 bSin4;
                    SUB_FLOAT32 bSub3;
                    SUB_FLOAT32 bSub4;
                    SUB_FLOAT32 bSub5;
                    SUB_FLOAT32 bSub6;
                    CONSTANT_FLOAT32 bc_0p0;
                    CONSTANT_FLOAT32 bc_9p81;
                    USUB_FLOAT32 bphi;
                    SATURATION_FLOAT32 btheta;
                } smeas;
/*              Sub-system prop                                                                                       */
                struct {
                    ADD_FLOAT32 bAdd1;
                    ADD_FLOAT32 bAdd10;
                    ADD_FLOAT32 bAdd11;
                    ADD_FLOAT32 bAdd12;
                    ADD_FLOAT32 bAdd13;
                    ADD_FLOAT32 bAdd14;
                    ADD_FLOAT32 bAdd15;
                    ADD_FLOAT32 bAdd16;
                    ADD_FLOAT32 bAdd2;
                    ADD_FLOAT32 bAdd3;
                    ADD_FLOAT32 bAdd4;
                    ADD_FLOAT32 bAdd5;
                    ADD_FLOAT32 bAdd6;
                    ADD_FLOAT32 bAdd7;
                    ADD_FLOAT32 bAdd8;
                    ADD_FLOAT32 bAdd9;
                    COS_FLOAT32 bCos1;
                    COS_FLOAT32 bCos2;
                    DIV_FLOAT32 bDiv1;
                    DIV_FLOAT32 bDiv2;
                    GAIN_FLOAT32 bGain10;
                    GAIN_FLOAT32 bGain3;
                    GAIN_FLOAT32 bGain4;
                    GAIN_FLOAT32 bGain5;
                    GAIN_FLOAT32 bGain6;
                    GAIN_FLOAT32 bGain7;
                    GAIN_FLOAT32 bGain8;
                    GAIN_FLOAT32 bGain9;
                    MULT_FLOAT32 bMult1;
                    MULT_FLOAT32 bMult10;
                    MULT_FLOAT32 bMult11;
                    MULT_FLOAT32 bMult12;
                    MULT_FLOAT32 bMult13;
                    MULT_FLOAT32 bMult14;
                    MULT_FLOAT32 bMult15;
                    MULT_FLOAT32 bMult16;
                    MULT_FLOAT32 bMult17;
                    MULT_FLOAT32 bMult18;
                    MULT_FLOAT32 bMult19;
                    MULT_FLOAT32 bMult2;
                    MULT_FLOAT32 bMult20;
                    MULT_FLOAT32 bMult3;
                    MULT_FLOAT32 bMult4;
                    MULT_FLOAT32 bMult5;
                    MULT_FLOAT32 bMult6;
                    MULT_FLOAT32 bMult7;
                    MULT_FLOAT32 bMult8;
                    MULT_FLOAT32 bMult9;
                    NEGATION_FLOAT32 bNegation3;
                    SIN_FLOAT32 bSin1;
                    SIN_FLOAT32 bSin2;
                    SUB_FLOAT32 bSub1;
                    SUB_FLOAT32 bSub2;
                    CONSTANT_FLOAT32 bc_1em06;
                    CONSTANT_FLOAT32 bc_1p0;
                    CONSTANT_FLOAT32 bc_6p148034394395376em06;
                } sprop;
                GAIN_FLOAT32 bGain2;
                NEGATION_FLOAT32 bNegation1;
                NEGATION_FLOAT32 bNegation2;
                AUTOSWITCH_FLOAT32 bP11_k;
                LOOPBREAKER_FLOAT32 bP11_z;
                AUTOSWITCH_FLOAT32 bP12_k;
                LOOPBREAKER_FLOAT32 bP12_z;
                AUTOSWITCH_FLOAT32 bP22_k;
                LOOPBREAKER_FLOAT32 bP22_z;
                SATURATION_FLOAT32 bSaturation1;
                CONSTANT_FLOAT32 bc_0p0;
                CONSTANT_FLOAT32 bc_0p030461741978670857;
                CONSTANT_FLOAT32 bc_1p0;
                SUB_FLOAT32 bfirst;
                GAIN_FLOAT32 bone;
                ATAN2_FLOAT32 bphi_acc0;
                AUTOSWITCH_FLOAT32 bphi_k;
                LOOPBREAKER_FLOAT32 bphi_z;
                LOOPBREAKER_FLOAT32 bstarted;
                ASIN_FLOAT32 btheta_acc0;
                AUTOSWITCH_FLOAT32 btheta_k;
                LOOPBREAKER_FLOAT32 btheta_z;
            } sekf;
/*          Sub-system gps                                                                                            */
            struct {
                ABS_FLOAT32 bAbs1;
                ABS_FLOAT32 bAbs2;
                ABS_FLOAT32 bAbs3;
                ADD_FLOAT32 bAdd41;
                ADD_FLOAT32 bAdd42;
                ADD_FLOAT32 bAdd43;
                ADD_FLOAT32 bAdd44;
                ADD_FLOAT32 bAdd45;
                ADD_FLOAT32 bAdd46;
                AUTOSWITCH_FLOAT32 bAutoSwitch1;
                AUTOSWITCH_FLOAT32 bAutoSwitch2;
                AUTOSWITCH_FLOAT32 bAutoSwitch3;
                COS_FLOAT32 bCos5;
                COS_FLOAT32 bCos6;
                DIV_FLOAT32 bDiv12;
                DIV_FLOAT32 bDiv13;
                GAIN_FLOAT32 bGain17;
                GAIN_FLOAT32 bGain18;
                GAIN_FLOAT32 bGain19;
                GAIN_FLOAT32 bGain20;
                GAIN_FLOAT32 bGain21;
                GAIN_FLOAT32 bGain22;
                GAIN_FLOAT32 bGain23;
                MULT_FLOAT32 bMult75;
                MULT_FLOAT32 bMult76;
                SIN_FLOAT32 bSin5;
                SIN_FLOAT32 bSin6;
                SUB_FLOAT32 bSub24;
                SUB_FLOAT32 bSub25;
                SUB_FLOAT32 bSub26;
                SUB_FLOAT32 bSub27;
                SUB_FLOAT32 bSub28;
                MAXIMUM_FLOAT32 bVg_safe;
                CONSTANT_FLOAT32 bc_0p0;
                CONSTANT_FLOAT32 bc_1p0;
                CONSTANT_FLOAT32 bc_5p0;
                AUTOSWITCH_FLOAT32 bchi;
                UADD_FLOAT32 bchi_corr;
                UADD_FLOAT32 bchi_pred;
                LOOPBREAKER_FLOAT32 bchi_z;
                SUB_FLOAT32 bfirst;
                LOOPBREAKER_FLOAT32 bgps_chi_z;
                GAIN_FLOAT32 bgps_chi_z_in;
                LOOPBREAKER_FLOAT32 bgps_e_z;
                GAIN_FLOAT32 bgps_e_z_in;
                LOOPBREAKER_FLOAT32 bgps_n_z;
                GAIN_FLOAT32 bgps_n_z_in;
                AUTOSWITCH_FLOAT32 bnew_fix;
                GAIN_FLOAT32 bone;
                AUTOSWITCH_FLOAT32 bpe;
                LOOPBREAKER_FLOAT32 bpe_z;
                AUTOSWITCH_FLOAT32 bpn;
                LOOPBREAKER_FLOAT32 bpn_z;
                LOOPBREAKER_FLOAT32 bstarted;
                USUB_FLOAT32 buSub1;
                USUB_FLOAT32 buSub2;
            } sgps;
            GAIN_FLOAT32 bGain1;
            SQRT_FLOAT32 bVa;
            AUTOSWITCH_FLOAT32 bVg;
            GAIN_FLOAT32 bVg_a;
            GAIN_FLOAT32 bVg_b;
            ADD_FLOAT32 bVg_mix;
            LOOPBREAKER_FLOAT32 bVg_z;
            CONSTANT_FLOAT32 bc_1p0;
            SUB_FLOAT32 bfirst;
            GAIN_FLOAT32 bh;
            GAIN_FLOAT32 bone;
            AUTOSWITCH_FLOAT32 bp;
            GAIN_FLOAT32 bp_a;
            GAIN_FLOAT32 bp_b;
            ADD_FLOAT32 bp_mix;
            LOOPBREAKER_FLOAT32 bp_z;
            AUTOSWITCH_FLOAT32 bpd;
            GAIN_FLOAT32 bpd_a;
            GAIN_FLOAT32 bpd_b;
            ADD_FLOAT32 bpd_mix;
            LOOPBREAKER_FLOAT32 bpd_z;
            AUTOSWITCH_FLOAT32 bps;
            GAIN_FLOAT32 bps_a;
            GAIN_FLOAT32 bps_b;
            ADD_FLOAT32 bps_mix;
            LOOPBREAKER_FLOAT32 bps_z;
            AUTOSWITCH_FLOAT32 bq;
            GAIN_FLOAT32 bq_a;
            GAIN_FLOAT32 bq_b;
            ADD_FLOAT32 bq_mix;
            LOOPBREAKER_FLOAT32 bq_z;
            AUTOSWITCH_FLOAT32 br;
            GAIN_FLOAT32 br_a;
            GAIN_FLOAT32 br_b;
            ADD_FLOAT32 br_mix;
            LOOPBREAKER_FLOAT32 br_z;
            LOOPBREAKER_FLOAT32 bstarted;
        } sest;
/*      Sub-system guide                                                                                              */
        struct {
/*          Sub-system line                                                                                           */
            struct {
                ADD_FLOAT32 bAdd47;
                ADD_FLOAT32 bAdd48;
                ADD_FLOAT32 bAdd49;
                ATAN2_FLOAT32 bAtan21;
                COS_FLOAT32 bCos7;
                DIV_FLOAT32 bDiv14;
                DIV_FLOAT32 bDiv15;
                DIV_FLOAT32 bDiv16;
                GAIN_FLOAT32 bGain24;
                GAIN_FLOAT32 bGain25;
                MULT_FLOAT32 bMult77;
                MULT_FLOAT32 bMult78;
                MULT_FLOAT32 bMult79;
                MULT_FLOAT32 bMult80;
                MULT_FLOAT32 bMult81;
                MULT_FLOAT32 bMult82;
                MULT_FLOAT32 bMult83;
                MULT_FLOAT32 bMult84;
                MULT_FLOAT32 bMult85;
                MULT_FLOAT32 bMult86;
                MULT_FLOAT32 bMult87;
                NEGATION_FLOAT32 bNegation7;
                NEGATION_FLOAT32 bNegation8;
                SIN_FLOAT32 bSin7;
                SQRT_FLOAT32 bSqrt1;
                SUB_FLOAT32 bSub29;
                SUB_FLOAT32 bSub30;
                SUB_FLOAT32 bSub31;
                SUB_FLOAT32 bSub32;
                SUB_FLOAT32 bSub33;
                SUB_FLOAT32 bSub34;
                SUB_FLOAT32 bSub35;
                CONSTANT_FLOAT32 bc_1p0;
                ATAN2_FLOAT32 bchi_q;
                SQRT_FLOAT32 bqne;
                USUB_FLOAT32 buSub3;
            } sline;
/*          Sub-system orbit                                                                                          */
            struct {
                ADD_FLOAT32 bAdd50;
                ADD_FLOAT32 bAdd51;
                ADD_FLOAT32 bAdd52;
                ATAN2_FLOAT32 bAtan22;
                ATAN2_FLOAT32 bAtan23;
                DIV_FLOAT32 bDiv17;
                DIV_FLOAT32 bDiv18;
                GAIN_FLOAT32 bGain26;
                GAIN_FLOAT32 bGain27;
                MULT_FLOAT32 bMult88;
                MULT_FLOAT32 bMult89;
                MULT_FLOAT32 bMult90;
                MULT_FLOAT32 bMult91;
                MULT_FLOAT32 bMult92;
                NEGATION_FLOAT32 bNegation9;
                SUB_FLOAT32 bSub36;
                SUB_FLOAT32 bSub37;
                SUB_FLOAT32 bSub38;
                CONSTANT_FLOAT32 bc_0p0;
                CONSTANT_FLOAT32 bc_1p0;
                CONSTANT_FLOAT32 bc_1p5707963267948966;
                USUB_FLOAT32 bchi_err;
                SQRT_FLOAT32 bdist;
                USUB_FLOAT32 buSub4;
                ATAN2_FLOAT32 bvarphi;
            } sorbit;
            CONSTANT_FLOAT32 bc_0p0;
            UADD_FLOAT32 bchi_c;
            AUTOSWITCH_FLOAT32 bchi_err;
            AUTOSWITCH_FLOAT32 bchi_err_path;
            AUTOSWITCH_FLOAT32 bh_c;
            AUTOSWITCH_FLOAT32 bh_path;
            AUTOSWITCH_FLOAT32 bphi_ff;
            AUTOSWITCH_FLOAT32 bphi_ff_path;
            USUB_FLOAT32 buSub5;
            USUB_FLOAT32 buSub6;
        } sguide;
/*      Sub-system lat                                                                                                */
        struct {
            ADD_FLOAT32 bAdd53;
            GAIN_FLOAT32 bGain28;
            GAIN_FLOAT32 bGain29;
            SUB_FLOAT32 bSub39;
            SUB_FLOAT32 bSub40;
            CONSTANT_FLOAT32 bc_0p0;
            CONSTANT_FLOAT32 bc_0p7853981633974483;
            CONSTANT_FLOAT32 bc_m0p7853981633974483;
            PILIMIT_FLOAT32 bcourse_pi;
            SATURATION_FLOAT32 bdelta_a;
            SATURATION_FLOAT32 bdelta_r;
            CONSTANT_BOOL benable;
            SATURATION_FLOAT32 bphi_c;
            TF1_FLOAT32 bwashout;
        } slat;
/*      Sub-system lon                                                                                                */
        struct {
            ADD_FLOAT32 bAdd54;
            PILIMIT_FLOAT32 bB_pi;
            PILIMIT_FLOAT32 bE_pi;
            GAIN_FLOAT32 bGain30;
            GAIN_FLOAT32 bGain31;
            GAIN_FLOAT32 bGain32;
            GAIN_FLOAT32 bGain33;
            MULT_FLOAT32 bMult93;
            MULT_FLOAT32 bMult94;
            SUB_FLOAT32 bSub41;
            SUB_FLOAT32 bSub42;
            SUB_FLOAT32 bSub43;
            SUB_FLOAT32 bSub44;
            SUB_FLOAT32 bSub45;
            SUB_FLOAT32 bSub46;
            SUB_FLOAT32 bSub47;
            PILIMIT_FLOAT32 bVa_pi;
            PILIMIT_FLOAT32 balt_pi;
            CONSTANT_FLOAT32 bc_0p0;
            CONSTANT_FLOAT32 bc_0p5235987755982988;
            CONSTANT_FLOAT32 bc_0p7735177207435225;
            CONSTANT_FLOAT32 bc_1p0;
            CONSTANT_FLOAT32 bc_m0p5235987755982988;
            SATURATION_FLOAT32 bdelta_e;
            AUTOSWITCH_FLOAT32 bdelta_t;
            CONSTANT_BOOL benable;
            SATURATION_FLOAT32 bh_err_sat;
            AUTOSWITCH_FLOAT32 btheta_c;
        } slon;
/*      Sub-system sel                                                                                                */
        struct {
            AUTOSWITCH_FLOAT32 bVa;
            AUTOSWITCH_FLOAT32 bVg;
            AUTOSWITCH_FLOAT32 bchi;
            AUTOSWITCH_FLOAT32 bh;
            AUTOSWITCH_FLOAT32 bp;
            AUTOSWITCH_FLOAT32 bpe;
            AUTOSWITCH_FLOAT32 bphi;
            AUTOSWITCH_FLOAT32 bpn;
            AUTOSWITCH_FLOAT32 bq;
            AUTOSWITCH_FLOAT32 br;
            AUTOSWITCH_FLOAT32 btheta;
        } ssel;
    } blocks;
/*  Inports                                                                                                           */
    struct {
        float32 baccel_x;
        float32 baccel_y;
        float32 baccel_z;
        float32 bcmd_Va;
        float32 bcmd_chi;
        float32 bcmd_h;
        float32 bdiff_pres;
        float32 bgps_Vg;
        float32 bgps_course;
        float32 bgps_e;
        float32 bgps_h;
        float32 bgps_n;
        float32 bgyro_x;
        float32 bgyro_y;
        float32 bgyro_z;
        float32 bmode_est;
        float32 bmode_guide;
        float32 bmode_lon;
        float32 bpath_c_d;
        float32 bpath_c_e;
        float32 bpath_c_n;
        float32 bpath_lambda;
        float32 bpath_q_d;
        float32 bpath_q_e;
        float32 bpath_q_n;
        float32 bpath_r_d;
        float32 bpath_r_e;
        float32 bpath_r_n;
        float32 bpath_rho;
        float32 bpath_type;
        float32 bstatic_pres;
        float32 btrue_Va;
        float32 btrue_Vg;
        float32 btrue_chi;
        float32 btrue_h;
        float32 btrue_p;
        float32 btrue_pe;
        float32 btrue_phi;
        float32 btrue_pn;
        float32 btrue_q;
        float32 btrue_r;
        float32 btrue_theta;
    } inports;
/*  Outports                                                                                                          */
    struct {
        float32* bo_delta_a;
        float32* bo_delta_e;
        float32* bo_delta_r;
        float32* bo_delta_t;
        float32* bo_est_Va;
        float32* bo_est_Vg;
        float32* bo_est_chi;
        float32* bo_est_h;
        float32* bo_est_p;
        float32* bo_est_pe;
        float32* bo_est_phi;
        float32* bo_est_pn;
        float32* bo_est_q;
        float32* bo_est_r;
        float32* bo_est_theta;
        float32* bo_ref_chi;
        float32* bo_ref_h;
        float32* bo_ref_phi;
        float32* bo_ref_theta;
    } outports;
};

/**********************************************************************************************************************/
/**     Externals                                                                                                    **/
/**********************************************************************************************************************/
extern struct X2cModel x2cModel;

extern const uint32 x2cModelIdentifier;

extern const tMaskParamExtRecord maskParamExtTable[1];
extern const tMaskParamDataRecord maskParamDataTable[1];

/**********************************************************************************************************************/
/**     Functions                                                                                                    **/
/**********************************************************************************************************************/
void X2C_Init(void);
void X2C_Update(void);
void X2C_Update_1(void);

#ifdef __cplusplus
}
#endif

#endif
