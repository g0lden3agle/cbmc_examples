/**
 * @file
 * @brief Generated model file.
 * 
 * Date:  2026-12-18 09:27
 * 
 * X2C-Version: 6.6.4297
 * X2C-Edition: Free
 */
/* This file is part of X2C. web: x2c.lcm.at                                                                          */

/* Model: foc_ctrl                                                                                                    */
/* Date:  2026-12-18 09:27                                                                                            */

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
#include "PILimit_FiP32.h"
#include "Int2Real_FiP32_Float32.h"
#include "RateLimiter_FiP32.h"
#include "TypeConv_Bool_FiP32.h"
#include "Gain_FiP32.h"
#include "Sin_FiP32.h"
#include "LoopBreaker_Bool.h"
#include "TypeConv_FiP32_Bool.h"
#include "Negation_FiP32.h"
#include "uSub_FiP32.h"
#include "Div_FiP32.h"
#include "Saturation_FiP32.h"
#include "Maximum_FiP32.h"
#include "Not_Bool.h"
#include "PT1_FiP32.h"
#include "Or_Bool.h"
#include "Constant_FiP32.h"
#include "AutoSwitch_FiP32.h"
#include "uI_FiP32.h"
#include "Minimum_FiP32.h"
#include "Sub_FiP32.h"
#include "Cos_FiP32.h"
#include "Delay_Bool.h"
#include "Mult_FiP32.h"
#include "And_Bool.h"
#include "Delay_FiP32.h"
#include "Real2Int_Float32_FiP32.h"
#include "L2Norm_FiP32.h"
#include "Add_FiP32.h"
#include "Scope_Main.h"
#include "CommonFcts.h"

/**********************************************************************************************************************/
/**     Defines                                                                                                      **/
/**********************************************************************************************************************/
#define FUNCTIONS \
    CONSTANT_BOOL_FUNCTIONS , \
    PILIMIT_FIP32_FUNCTIONS , \
    INT2REAL_FIP32_FLOAT32_FUNCTIONS , \
    RATELIMITER_FIP32_FUNCTIONS , \
    TYPECONV_BOOL_FIP32_FUNCTIONS , \
    GAIN_FIP32_FUNCTIONS , \
    SIN_FIP32_FUNCTIONS , \
    LOOPBREAKER_BOOL_FUNCTIONS , \
    TYPECONV_FIP32_BOOL_FUNCTIONS , \
    NEGATION_FIP32_FUNCTIONS , \
    USUB_FIP32_FUNCTIONS , \
    DIV_FIP32_FUNCTIONS , \
    SATURATION_FIP32_FUNCTIONS , \
    MAXIMUM_FIP32_FUNCTIONS , \
    NOT_BOOL_FUNCTIONS , \
    PT1_FIP32_FUNCTIONS , \
    OR_BOOL_FUNCTIONS , \
    CONSTANT_FIP32_FUNCTIONS , \
    AUTOSWITCH_FIP32_FUNCTIONS , \
    UI_FIP32_FUNCTIONS , \
    MINIMUM_FIP32_FUNCTIONS , \
    SUB_FIP32_FUNCTIONS , \
    COS_FIP32_FUNCTIONS , \
    DELAY_BOOL_FUNCTIONS , \
    MULT_FIP32_FUNCTIONS , \
    AND_BOOL_FUNCTIONS , \
    DELAY_FIP32_FUNCTIONS , \
    REAL2INT_FLOAT32_FIP32_FUNCTIONS , \
    L2NORM_FIP32_FUNCTIONS , \
    ADD_FIP32_FUNCTIONS , \
    SCOPE_MAIN_FUNCTIONS

#define PARAMETER_TABLE \
    { 1u, &x2cModel.blocks.sangle.btheta } , \
    { 2u, &x2cModel.blocks.sangle.btheta_ol } , \
    { 3u, &x2cModel.blocks.sangle.bw_ref_rl } , \
    { 4u, &x2cModel.blocks.sclarke.bi_beta } , \
    { 5u, &x2cModel.blocks.sclarke.bia_k } , \
    { 6u, &x2cModel.blocks.sclarke.bib_k } , \
    { 7u, &x2cModel.blocks.scurr.berr_d } , \
    { 8u, &x2cModel.blocks.scurr.berr_q } , \
    { 9u, &x2cModel.blocks.scurr.bff_d } , \
    { 10u, &x2cModel.blocks.scurr.bff_q } , \
    { 11u, &x2cModel.blocks.scurr.bff_q_l } , \
    { 12u, &x2cModel.blocks.scurr.bff_q_psi } , \
    { 13u, &x2cModel.blocks.scurr.bpi_d } , \
    { 14u, &x2cModel.blocks.scurr.bpi_q } , \
    { 15u, &x2cModel.blocks.scurr.bvd } , \
    { 16u, &x2cModel.blocks.scurr.bvmax } , \
    { 17u, &x2cModel.blocks.scurr.bvmin } , \
    { 18u, &x2cModel.blocks.scurr.bvq } , \
    { 19u, &x2cModel.blocks.scurr.sw.berr } , \
    { 20u, &x2cModel.blocks.scurr.sw.bhi } , \
    { 21u, &x2cModel.blocks.scurr.sw.blo } , \
    { 22u, &x2cModel.blocks.scurr.sw.bpi } , \
    { 23u, &x2cModel.blocks.scurr.bw_id } , \
    { 24u, &x2cModel.blocks.scurr.bw_iq } , \
    { 25u, &x2cModel.blocks.bduty_a_f } , \
    { 26u, &x2cModel.blocks.bduty_b_f } , \
    { 27u, &x2cModel.blocks.bduty_c_f } , \
    { 28u, &x2cModel.blocks.bid_f } , \
    { 29u, &x2cModel.blocks.sinp.bclosed_loop_q } , \
    { 30u, &x2cModel.blocks.sinp.bia_q } , \
    { 31u, &x2cModel.blocks.sinp.bia_s } , \
    { 32u, &x2cModel.blocks.sinp.bib_q } , \
    { 33u, &x2cModel.blocks.sinp.bib_s } , \
    { 34u, &x2cModel.blocks.sinp.bvdc_q } , \
    { 35u, &x2cModel.blocks.sinp.bvdc_s } , \
    { 36u, &x2cModel.blocks.sinp.bw_ref_q } , \
    { 37u, &x2cModel.blocks.sinp.bw_ref_s } , \
    { 38u, &x2cModel.blocks.sinp.bzero } , \
    { 39u, &x2cModel.blocks.biq_f } , \
    { 40u, &x2cModel.blocks.smod.ba_half } , \
    { 41u, &x2cModel.blocks.smod.bb_s3 } , \
    { 42u, &x2cModel.blocks.smod.bd_c } , \
    { 43u, &x2cModel.blocks.smod.bd_s } , \
    { 44u, &x2cModel.blocks.smod.bda } , \
    { 45u, &x2cModel.blocks.smod.bda_raw } , \
    { 46u, &x2cModel.blocks.smod.bda_sat } , \
    { 47u, &x2cModel.blocks.smod.bdb } , \
    { 48u, &x2cModel.blocks.smod.bdb_raw } , \
    { 49u, &x2cModel.blocks.smod.bdb_sat } , \
    { 50u, &x2cModel.blocks.smod.bdc } , \
    { 51u, &x2cModel.blocks.smod.bdc_raw } , \
    { 52u, &x2cModel.blocks.smod.bdc_sat } , \
    { 53u, &x2cModel.blocks.smod.bhalf } , \
    { 54u, &x2cModel.blocks.smod.bm_alpha } , \
    { 55u, &x2cModel.blocks.smod.bm_beta } , \
    { 56u, &x2cModel.blocks.smod.bmax_ab } , \
    { 57u, &x2cModel.blocks.smod.bmid } , \
    { 58u, &x2cModel.blocks.smod.bmin_ab } , \
    { 59u, &x2cModel.blocks.smod.boffset } , \
    { 60u, &x2cModel.blocks.smod.bq_c } , \
    { 61u, &x2cModel.blocks.smod.bq_s } , \
    { 62u, &x2cModel.blocks.smod.bva_k } , \
    { 63u, &x2cModel.blocks.smod.bva_zs } , \
    { 64u, &x2cModel.blocks.smod.bvb } , \
    { 65u, &x2cModel.blocks.smod.bvb_k } , \
    { 66u, &x2cModel.blocks.smod.bvb_zs } , \
    { 67u, &x2cModel.blocks.smod.bvc } , \
    { 68u, &x2cModel.blocks.smod.bvc_k } , \
    { 69u, &x2cModel.blocks.smod.bvc_zs } , \
    { 70u, &x2cModel.blocks.smod.bvmax_ph } , \
    { 71u, &x2cModel.blocks.smod.bvmin_ph } , \
    { 72u, &x2cModel.blocks.spark.ba_c } , \
    { 73u, &x2cModel.blocks.spark.ba_s } , \
    { 74u, &x2cModel.blocks.spark.bb_c } , \
    { 75u, &x2cModel.blocks.spark.bb_s } , \
    { 76u, &x2cModel.blocks.spark.bcos } , \
    { 77u, &x2cModel.blocks.spark.bid } , \
    { 78u, &x2cModel.blocks.spark.biq } , \
    { 79u, &x2cModel.blocks.spark.bsin } , \
    { 80u, &x2cModel.blocks.sprot.bactive } , \
    { 81u, &x2cModel.blocks.sprot.bactive_prev } , \
    { 82u, &x2cModel.blocks.sprot.bactive_q } , \
    { 83u, &x2cModel.blocks.sprot.bfault } , \
    { 84u, &x2cModel.blocks.sprot.bfault_prev } , \
    { 85u, &x2cModel.blocks.sprot.bi_mag } , \
    { 86u, &x2cModel.blocks.sprot.bnfault } , \
    { 87u, &x2cModel.blocks.sprot.bnfault_prev } , \
    { 88u, &x2cModel.blocks.sprot.bone } , \
    { 89u, &x2cModel.blocks.sprot.bover } , \
    { 90u, &x2cModel.blocks.sprot.bover_or_latched } , \
    { 91u, &x2cModel.blocks.sprot.bover_q } , \
    { 92u, &x2cModel.blocks.sspeed.bdtheta } , \
    { 93u, &x2cModel.blocks.sspeed.bdtheta_ok } , \
    { 94u, &x2cModel.blocks.sspeed.bone } , \
    { 95u, &x2cModel.blocks.sspeed.bstarted } , \
    { 96u, &x2cModel.blocks.sspeed.bstarted_q } , \
    { 97u, &x2cModel.blocks.sspeed.btheta_z } , \
    { 98u, &x2cModel.blocks.sspeed.bw_est } , \
    { 99u, &x2cModel.blocks.sspeed.bw_raw } , \
    { 100u, &x2cModel.blocks.svlim.bmd } , \
    { 101u, &x2cModel.blocks.svlim.bmq } , \
    { 102u, &x2cModel.blocks.svlim.bscale } , \
    { 103u, &x2cModel.blocks.svlim.bv_mag } , \
    { 104u, &x2cModel.blocks.svlim.bvd_l } , \
    { 105u, &x2cModel.blocks.svlim.bvq_l } , \
    { 106u, &x2cModel.blocks.bw_est_f } , \
    { 121u, &x2cScope }

#define INPORT_PARAMID_TABLE \
    { 107u, 1u, &x2cModel.inports.bclosed_loop } , \
    { 108u, 1u, &x2cModel.inports.benable } , \
    { 109u, 4u, &x2cModel.inports.bia } , \
    { 110u, 4u, &x2cModel.inports.bib } , \
    { 111u, 4u, &x2cModel.inports.btheta_enc } , \
    { 112u, 4u, &x2cModel.inports.bvdc } , \
    { 113u, 4u, &x2cModel.inports.bw_ref } 

#define OUTPORT_PARAMID_TABLE \
    { 114u, 4u, &x2cModel.outports.bo_duty_a } , \
    { 115u, 4u, &x2cModel.outports.bo_duty_b } , \
    { 116u, 4u, &x2cModel.outports.bo_duty_c } , \
    { 117u, 1u, &x2cModel.outports.bo_fault } , \
    { 118u, 4u, &x2cModel.outports.bo_id } , \
    { 119u, 4u, &x2cModel.outports.bo_iq } , \
    { 120u, 4u, &x2cModel.outports.bo_w_est } 


/**********************************************************************************************************************/
/**                                            Model structure definition                                            **/
/**********************************************************************************************************************/
struct X2cModel {
/*  Control Blocks                                                                                                    */
    struct {
/*      Sub-system angle                                                                                              */
        struct {
            AUTOSWITCH_FIP32 btheta;
            UI_FIP32 btheta_ol;
            RATELIMITER_FIP32 bw_ref_rl;
        } sangle;
/*      Sub-system clarke                                                                                             */
        struct {
            ADD_FIP32 bi_beta;
            GAIN_FIP32 bia_k;
            GAIN_FIP32 bib_k;
        } sclarke;
/*      Sub-system curr                                                                                               */
        struct {
/*          Sub-system w                                                                                              */
            struct {
                SUB_FIP32 berr;
                CONSTANT_FIP32 bhi;
                CONSTANT_FIP32 blo;
                PILIMIT_FIP32 bpi;
            } sw;
            SUB_FIP32 berr_d;
            SUB_FIP32 berr_q;
            GAIN_FIP32 bff_d;
            ADD_FIP32 bff_q;
            GAIN_FIP32 bff_q_l;
            GAIN_FIP32 bff_q_psi;
            PILIMIT_FIP32 bpi_d;
            PILIMIT_FIP32 bpi_q;
            ADD_FIP32 bvd;
            GAIN_FIP32 bvmax;
            NEGATION_FIP32 bvmin;
            ADD_FIP32 bvq;
            MULT_FIP32 bw_id;
            MULT_FIP32 bw_iq;
        } scurr;
/*      Sub-system inp                                                                                                */
        struct {
            TYPECONV_BOOL_FIP32 bclosed_loop_q;
            REAL2INT_FLOAT32_FIP32 bia_q;
            SATURATION_FIP32 bia_s;
            REAL2INT_FLOAT32_FIP32 bib_q;
            SATURATION_FIP32 bib_s;
            REAL2INT_FLOAT32_FIP32 bvdc_q;
            SATURATION_FIP32 bvdc_s;
            REAL2INT_FLOAT32_FIP32 bw_ref_q;
            SATURATION_FIP32 bw_ref_s;
            CONSTANT_FIP32 bzero;
        } sinp;
/*      Sub-system mod                                                                                                */
        struct {
            GAIN_FIP32 ba_half;
            GAIN_FIP32 bb_s3;
            MULT_FIP32 bd_c;
            MULT_FIP32 bd_s;
            AUTOSWITCH_FIP32 bda;
            ADD_FIP32 bda_raw;
            SATURATION_FIP32 bda_sat;
            AUTOSWITCH_FIP32 bdb;
            ADD_FIP32 bdb_raw;
            SATURATION_FIP32 bdb_sat;
            AUTOSWITCH_FIP32 bdc;
            ADD_FIP32 bdc_raw;
            SATURATION_FIP32 bdc_sat;
            CONSTANT_FIP32 bhalf;
            SUB_FIP32 bm_alpha;
            ADD_FIP32 bm_beta;
            MAXIMUM_FIP32 bmax_ab;
            ADD_FIP32 bmid;
            MINIMUM_FIP32 bmin_ab;
            GAIN_FIP32 boffset;
            MULT_FIP32 bq_c;
            MULT_FIP32 bq_s;
            GAIN_FIP32 bva_k;
            ADD_FIP32 bva_zs;
            ADD_FIP32 bvb;
            GAIN_FIP32 bvb_k;
            ADD_FIP32 bvb_zs;
            SUB_FIP32 bvc;
            GAIN_FIP32 bvc_k;
            ADD_FIP32 bvc_zs;
            MAXIMUM_FIP32 bvmax_ph;
            MINIMUM_FIP32 bvmin_ph;
        } smod;
/*      Sub-system park                                                                                               */
        struct {
            MULT_FIP32 ba_c;
            MULT_FIP32 ba_s;
            MULT_FIP32 bb_c;
            MULT_FIP32 bb_s;
            COS_FIP32 bcos;
            ADD_FIP32 bid;
            SUB_FIP32 biq;
            SIN_FIP32 bsin;
        } spark;
/*      Sub-system prot                                                                                               */
        struct {
            AND_BOOL bactive;
            AND_BOOL bactive_prev;
            TYPECONV_BOOL_FIP32 bactive_q;
            AND_BOOL bfault;
            LOOPBREAKER_BOOL bfault_prev;
            L2NORM_FIP32 bi_mag;
            NOT_BOOL bnfault;
            NOT_BOOL bnfault_prev;
            CONSTANT_FIP32 bone;
            TYPECONV_FIP32_BOOL bover;
            OR_BOOL bover_or_latched;
            AUTOSWITCH_FIP32 bover_q;
        } sprot;
/*      Sub-system speed                                                                                              */
        struct {
            USUB_FIP32 bdtheta;
            AUTOSWITCH_FIP32 bdtheta_ok;
            CONSTANT_BOOL bone;
            DELAY_BOOL bstarted;
            TYPECONV_BOOL_FIP32 bstarted_q;
            DELAY_FIP32 btheta_z;
            PT1_FIP32 bw_est;
            GAIN_FIP32 bw_raw;
        } sspeed;
/*      Sub-system vlim                                                                                               */
        struct {
            DIV_FIP32 bmd;
            DIV_FIP32 bmq;
            DIV_FIP32 bscale;
            L2NORM_FIP32 bv_mag;
            MULT_FIP32 bvd_l;
            MULT_FIP32 bvq_l;
        } svlim;
        INT2REAL_FIP32_FLOAT32 bduty_a_f;
        INT2REAL_FIP32_FLOAT32 bduty_b_f;
        INT2REAL_FIP32_FLOAT32 bduty_c_f;
        INT2REAL_FIP32_FLOAT32 bid_f;
        INT2REAL_FIP32_FLOAT32 biq_f;
        INT2REAL_FIP32_FLOAT32 bw_est_f;
    } blocks;
/*  Inports                                                                                                           */
    struct {
        bool bclosed_loop;
        bool benable;
        float32 bia;
        float32 bib;
        int32 btheta_enc;
        float32 bvdc;
        float32 bw_ref;
    } inports;
/*  Outports                                                                                                          */
    struct {
        float32* bo_duty_a;
        float32* bo_duty_b;
        float32* bo_duty_c;
        bool* bo_fault;
        float32* bo_id;
        float32* bo_iq;
        float32* bo_w_est;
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
