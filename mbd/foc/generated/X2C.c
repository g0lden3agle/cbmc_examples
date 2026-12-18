/* This file is part of X2C. web: x2c.lcm.at                                                                          */

/* Model: foc_ctrl                                                                                                    */
/* Date:  2026-12-18 09:58                                                                                            */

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
const uint32 x2cModelIdentifier = 0xDFE0B6BEu;

/**********************************************************************************************************************/
/**                                                       Scope                                                      **/
/**********************************************************************************************************************/
SCOPE_MAIN x2cScope;

/* Block function table                                                                                               */
static const tBlockFunctions blockFunctionTable [32] = {
    FUNCTIONS,
    { 0u, NULL, NULL, NULL, NULL, NULL } /* End of table entry */
};

/* Parameter identifier table                                                                                         */
static const tParameterTable parameterIdTable [108] = {
    PARAMETER_TABLE,
    { 0u, NULL } /* End of table entry */
};

/* Inport Parameter identifier table                                                                                  */
static const tIoParamIdEntry inportParamIdTable [8] = {
    INPORT_PARAMID_TABLE, 
    { 0u, 0u, NULL } /* End of table entry */
};

/* Outport Parameter identifier table                                                                                 */
static const tIoParamIdEntry outportParamIdTable [8] = {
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
    return ((float_CoT)5.0E-5);
}

/**********************************************************************************************************************/
/**                                                  Initialization                                                  **/
/**********************************************************************************************************************/
void X2C_Init(void)
{
    /******************************************************************************************************************/
    /**                                          Initialize Block Parameters                                         **/
    /******************************************************************************************************************/

    /* Block: angle/theta                                                                                             */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sangle.btheta.Thresh_up = 1073741824;
    x2cModel.blocks.sangle.btheta.Thresh_down = 1073741824;
    x2cModel.blocks.sangle.btheta.Status = &RamTable_int32[0];

    /* Block: angle/theta_ol                                                                                          */
    /* Ki = 763.944                                                                                                   */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.sangle.btheta_ol.b0 = 82027862;
    x2cModel.blocks.sangle.btheta_ol.sfr = 31u;
    x2cModel.blocks.sangle.btheta_ol.i_old = 0;
    x2cModel.blocks.sangle.btheta_ol.enable_old = 0u;

    /* Block: angle/w_ref_rl                                                                                          */
    /* Tr = 0.2                                                                                                       */
    /* Tf = 0.2                                                                                                       */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.sangle.bw_ref_rl.RateUp = 536871;
    x2cModel.blocks.sangle.bw_ref_rl.RateDown = 536871;
    x2cModel.blocks.sangle.bw_ref_rl.enable_old = 0u;

    /* Block: clarke/i_beta                                                                                           */

    /* Block: clarke/ia_k                                                                                             */
    /* Gain = 0.57735                                                                                                 */
    x2cModel.blocks.sclarke.bia_k.V = 1239849684;
    x2cModel.blocks.sclarke.bia_k.sfr = 31u;

    /* Block: clarke/ib_k                                                                                             */
    /* Gain = 1.1547                                                                                                  */
    x2cModel.blocks.sclarke.bib_k.V = 1239849684;
    x2cModel.blocks.sclarke.bib_k.sfr = 30u;

    /* Block: curr/err_d                                                                                              */

    /* Block: curr/err_q                                                                                              */

    /* Block: curr/ff_d                                                                                               */
    /* Gain = -0.75                                                                                                   */
    x2cModel.blocks.scurr.bff_d.V = -1610612736;
    x2cModel.blocks.scurr.bff_d.sfr = 31u;

    /* Block: curr/ff_q                                                                                               */

    /* Block: curr/ff_q_l                                                                                             */
    /* Gain = 0.75                                                                                                    */
    x2cModel.blocks.scurr.bff_q_l.V = 1610612736;
    x2cModel.blocks.scurr.bff_q_l.sfr = 31u;

    /* Block: curr/ff_q_psi                                                                                           */
    /* Gain = 0.525                                                                                                   */
    x2cModel.blocks.scurr.bff_q_psi.V = 1127428915;
    x2cModel.blocks.scurr.bff_q_psi.sfr = 31u;

    /* Block: curr/pi_d                                                                                               */
    /* Kp = 2.08333                                                                                                   */
    /* Ki = 1250.0                                                                                                    */
    /* initHandling = initialize integral                                                                             */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.scurr.bpi_d.b0 = 134217728;
    x2cModel.blocks.scurr.bpi_d.b1 = 1118479277;
    x2cModel.blocks.scurr.bpi_d.sfrb0 = 31u;
    x2cModel.blocks.scurr.bpi_d.sfrb1 = 29u;
    x2cModel.blocks.scurr.bpi_d.i_old = 0;
    x2cModel.blocks.scurr.bpi_d.enable_old = 0u;
    x2cModel.blocks.scurr.bpi_d.initHandling = 0u;

    /* Block: curr/pi_q                                                                                               */
    /* Kp = 2.08333                                                                                                   */
    /* Ki = 1250.0                                                                                                    */
    /* initHandling = initialize integral                                                                             */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.scurr.bpi_q.b0 = 134217728;
    x2cModel.blocks.scurr.bpi_q.b1 = 1118479277;
    x2cModel.blocks.scurr.bpi_q.sfrb0 = 31u;
    x2cModel.blocks.scurr.bpi_q.sfrb1 = 29u;
    x2cModel.blocks.scurr.bpi_q.i_old = 0;
    x2cModel.blocks.scurr.bpi_q.enable_old = 0u;
    x2cModel.blocks.scurr.bpi_q.initHandling = 0u;

    /* Block: curr/vd                                                                                                 */

    /* Block: curr/vmax                                                                                               */
    /* Gain = 0.548483                                                                                                */
    x2cModel.blocks.scurr.bvmax.V = 1177858274;
    x2cModel.blocks.scurr.bvmax.sfr = 31u;

    /* Block: curr/vmin                                                                                               */

    /* Block: curr/vq                                                                                                 */

    /* Block: curr/w/err                                                                                              */

    /* Block: curr/w/hi                                                                                               */
    /* Value = 0.4                                                                                                    */
    x2cModel.blocks.scurr.sw.bhi.K = 858993459;

    /* Block: curr/w/lo                                                                                               */
    /* Value = -0.4                                                                                                   */
    x2cModel.blocks.scurr.sw.blo.K = -858993459;

    /* Block: curr/w/pi                                                                                               */
    /* Kp = 4.03919                                                                                                   */
    /* Ki = 352.486                                                                                                   */
    /* initHandling = initialize integral                                                                             */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.scurr.sw.bpi.b0 = 37847896;
    x2cModel.blocks.scurr.sw.bpi.b1 = 1084261810;
    x2cModel.blocks.scurr.sw.bpi.sfrb0 = 31u;
    x2cModel.blocks.scurr.sw.bpi.sfrb1 = 28u;
    x2cModel.blocks.scurr.sw.bpi.i_old = 0;
    x2cModel.blocks.scurr.sw.bpi.enable_old = 0u;
    x2cModel.blocks.scurr.sw.bpi.initHandling = 0u;

    /* Block: curr/w_id                                                                                               */

    /* Block: curr/w_iq                                                                                               */

    /* Block: duty_a_f                                                                                                */
    /* Scale = 1.0                                                                                                    */
    x2cModel.blocks.bduty_a_f.scale = 0.00000000046566129f;

    /* Block: duty_b_f                                                                                                */
    /* Scale = 1.0                                                                                                    */
    x2cModel.blocks.bduty_b_f.scale = 0.00000000046566129f;

    /* Block: duty_c_f                                                                                                */
    /* Scale = 1.0                                                                                                    */
    x2cModel.blocks.bduty_c_f.scale = 0.00000000046566129f;

    /* Block: id_f                                                                                                    */
    /* Scale = 20.0                                                                                                   */
    x2cModel.blocks.bid_f.scale = 0.00000000931322575f;

    /* Block: inp/closed_loop_q                                                                                       */

    /* Block: inp/ia_q                                                                                                */
    /* Scale = 20.0                                                                                                   */
    x2cModel.blocks.sinp.bia_q.scale = 107374182.4f;

    /* Block: inp/ia_s                                                                                                */
    /* max = 0.95                                                                                                     */
    /* min = -0.95                                                                                                    */
    x2cModel.blocks.sinp.bia_s.max = 2040109466;
    x2cModel.blocks.sinp.bia_s.min = -2040109466;

    /* Block: inp/ib_q                                                                                                */
    /* Scale = 20.0                                                                                                   */
    x2cModel.blocks.sinp.bib_q.scale = 107374182.4f;

    /* Block: inp/ib_s                                                                                                */
    /* max = 0.95                                                                                                     */
    /* min = -0.95                                                                                                    */
    x2cModel.blocks.sinp.bib_s.max = 2040109466;
    x2cModel.blocks.sinp.bib_s.min = -2040109466;

    /* Block: inp/vdc_q                                                                                               */
    /* Scale = 32.0                                                                                                   */
    x2cModel.blocks.sinp.bvdc_q.scale = 67108864.0f;

    /* Block: inp/vdc_s                                                                                               */
    /* max = 0.999                                                                                                    */
    /* min = 0.1                                                                                                      */
    x2cModel.blocks.sinp.bvdc_s.max = 2145336164;
    x2cModel.blocks.sinp.bvdc_s.min = 214748365;

    /* Block: inp/w_ref_q                                                                                             */
    /* Scale = 600.0                                                                                                  */
    x2cModel.blocks.sinp.bw_ref_q.scale = 3579139.4133333336f;

    /* Block: inp/w_ref_s                                                                                             */
    /* max = 0.9                                                                                                      */
    /* min = -0.9                                                                                                     */
    x2cModel.blocks.sinp.bw_ref_s.max = 1932735283;
    x2cModel.blocks.sinp.bw_ref_s.min = -1932735283;

    /* Block: inp/zero                                                                                                */
    /* Value = 0.0                                                                                                    */
    x2cModel.blocks.sinp.bzero.K = 0;

    /* Block: iq_f                                                                                                    */
    /* Scale = 20.0                                                                                                   */
    x2cModel.blocks.biq_f.scale = 0.00000000931322575f;

    /* Block: mod/a_half                                                                                              */
    /* Gain = -0.5                                                                                                    */
    x2cModel.blocks.smod.ba_half.V = -1073741824;
    x2cModel.blocks.smod.ba_half.sfr = 31u;

    /* Block: mod/b_s3                                                                                                */
    /* Gain = 0.866025                                                                                                */
    x2cModel.blocks.smod.bb_s3.V = 1859774526;
    x2cModel.blocks.smod.bb_s3.sfr = 31u;

    /* Block: mod/d_c                                                                                                 */

    /* Block: mod/d_s                                                                                                 */

    /* Block: mod/da                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.smod.bda.Thresh_up = 1073741824;
    x2cModel.blocks.smod.bda.Thresh_down = 1073741824;
    x2cModel.blocks.smod.bda.Status = &RamTable_int32[1];

    /* Block: mod/da_raw                                                                                              */

    /* Block: mod/da_sat                                                                                              */
    /* max = 0.999999                                                                                                 */
    /* min = 0.0                                                                                                      */
    x2cModel.blocks.smod.bda_sat.max = 2147481501;
    x2cModel.blocks.smod.bda_sat.min = 0;

    /* Block: mod/db                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.smod.bdb.Thresh_up = 1073741824;
    x2cModel.blocks.smod.bdb.Thresh_down = 1073741824;
    x2cModel.blocks.smod.bdb.Status = &RamTable_int32[2];

    /* Block: mod/db_raw                                                                                              */

    /* Block: mod/db_sat                                                                                              */
    /* max = 0.999999                                                                                                 */
    /* min = 0.0                                                                                                      */
    x2cModel.blocks.smod.bdb_sat.max = 2147481501;
    x2cModel.blocks.smod.bdb_sat.min = 0;

    /* Block: mod/dc                                                                                                  */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.smod.bdc.Thresh_up = 1073741824;
    x2cModel.blocks.smod.bdc.Thresh_down = 1073741824;
    x2cModel.blocks.smod.bdc.Status = &RamTable_int32[3];

    /* Block: mod/dc_raw                                                                                              */

    /* Block: mod/dc_sat                                                                                              */
    /* max = 0.999999                                                                                                 */
    /* min = 0.0                                                                                                      */
    x2cModel.blocks.smod.bdc_sat.max = 2147481501;
    x2cModel.blocks.smod.bdc_sat.min = 0;

    /* Block: mod/half                                                                                                */
    /* Value = 0.5                                                                                                    */
    x2cModel.blocks.smod.bhalf.K = 1073741824;

    /* Block: mod/m_alpha                                                                                             */

    /* Block: mod/m_beta                                                                                              */

    /* Block: mod/max_ab                                                                                              */

    /* Block: mod/mid                                                                                                 */

    /* Block: mod/min_ab                                                                                              */

    /* Block: mod/offset                                                                                              */
    /* Gain = -0.5                                                                                                    */
    x2cModel.blocks.smod.boffset.V = -1073741824;
    x2cModel.blocks.smod.boffset.sfr = 31u;

    /* Block: mod/q_c                                                                                                 */

    /* Block: mod/q_s                                                                                                 */

    /* Block: mod/va_k                                                                                                */
    /* Gain = 0.548483                                                                                                */
    x2cModel.blocks.smod.bva_k.V = 1177858274;
    x2cModel.blocks.smod.bva_k.sfr = 31u;

    /* Block: mod/va_zs                                                                                               */

    /* Block: mod/vb                                                                                                  */

    /* Block: mod/vb_k                                                                                                */
    /* Gain = 0.548483                                                                                                */
    x2cModel.blocks.smod.bvb_k.V = 1177858274;
    x2cModel.blocks.smod.bvb_k.sfr = 31u;

    /* Block: mod/vb_zs                                                                                               */

    /* Block: mod/vc                                                                                                  */

    /* Block: mod/vc_k                                                                                                */
    /* Gain = 0.548483                                                                                                */
    x2cModel.blocks.smod.bvc_k.V = 1177858274;
    x2cModel.blocks.smod.bvc_k.sfr = 31u;

    /* Block: mod/vc_zs                                                                                               */

    /* Block: mod/vmax_ph                                                                                             */

    /* Block: mod/vmin_ph                                                                                             */

    /* Block: park/a_c                                                                                                */

    /* Block: park/a_s                                                                                                */

    /* Block: park/b_c                                                                                                */

    /* Block: park/b_s                                                                                                */

    /* Block: park/cos                                                                                                */

    /* Block: park/id                                                                                                 */

    /* Block: park/iq                                                                                                 */

    /* Block: park/sin                                                                                                */

    /* Block: prot/active                                                                                             */

    /* Block: prot/active_prev                                                                                        */

    /* Block: prot/active_q                                                                                           */

    /* Block: prot/fault                                                                                              */

    /* Block: prot/fault_prev                                                                                         */

    /* Block: prot/i_mag                                                                                              */

    /* Block: prot/nfault                                                                                             */

    /* Block: prot/nfault_prev                                                                                        */

    /* Block: prot/one                                                                                                */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.sprot.bone.K = 2147483647;

    /* Block: prot/over                                                                                               */

    /* Block: prot/over_or_latched                                                                                    */

    /* Block: prot/over_q                                                                                             */
    /* Thresh_up = 0.6                                                                                                */
    /* Thresh_down = 0.6                                                                                              */
    x2cModel.blocks.sprot.bover_q.Thresh_up = 1288490189;
    x2cModel.blocks.sprot.bover_q.Thresh_down = 1288490189;
    x2cModel.blocks.sprot.bover_q.Status = &RamTable_int32[4];

    /* Block: speed/dtheta                                                                                            */

    /* Block: speed/dtheta_ok                                                                                         */
    /* Thresh_up = 0.5                                                                                                */
    /* Thresh_down = 0.5                                                                                              */
    x2cModel.blocks.sspeed.bdtheta_ok.Thresh_up = 1073741824;
    x2cModel.blocks.sspeed.bdtheta_ok.Thresh_down = 1073741824;
    x2cModel.blocks.sspeed.bdtheta_ok.Status = &RamTable_int32[5];

    /* Block: speed/one                                                                                               */
    /* Value = 1.0                                                                                                    */
    x2cModel.blocks.sspeed.bone.K = 1u;

    /* Block: speed/started                                                                                           */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.sspeed.bstarted.In_old = 0u;

    /* Block: speed/started_q                                                                                         */

    /* Block: speed/theta_z                                                                                           */
    /* ts_fact = 1.0                                                                                                  */
    x2cModel.blocks.sspeed.btheta_z.In_old = 0;

    /* Block: speed/w_est                                                                                             */
    /* V = 1.0                                                                                                        */
    /* fc = 80.0                                                                                                      */
    /* ts_fact = 1.0                                                                                                  */
    /* method = zoh                                                                                                   */
    x2cModel.blocks.sspeed.bw_est.b0 = 53299563;
    x2cModel.blocks.sspeed.bw_est.b1 = 0;
    x2cModel.blocks.sspeed.bw_est.a0 = -2094184085;
    x2cModel.blocks.sspeed.bw_est.sfrb = 31u;
    x2cModel.blocks.sspeed.bw_est.sfra = 31u;
    x2cModel.blocks.sspeed.bw_est.in_old = 0;

    /* Block: speed/w_raw                                                                                             */
    /* Gain = 26.1799                                                                                                 */
    x2cModel.blocks.sspeed.bw_raw.V = 1756903349;
    x2cModel.blocks.sspeed.bw_raw.sfr = 26u;

    /* Block: vlim/md                                                                                                 */

    /* Block: vlim/mq                                                                                                 */

    /* Block: vlim/scale                                                                                              */

    /* Block: vlim/v_mag                                                                                              */

    /* Block: vlim/vd_l                                                                                               */

    /* Block: vlim/vq_l                                                                                               */

    /* Block: w_est_f                                                                                                 */
    /* Scale = 600.0                                                                                                  */
    x2cModel.blocks.bw_est_f.scale = 0.00000027939677238f;


    /* Initialize RAM table content */
    initRamTables();

    /******************************************************************************************************************/
    /**                                              Initialize Inports                                              **/
    /******************************************************************************************************************/
    x2cModel.inports.bclosed_loop = false;
    x2cModel.inports.benable = false;
    x2cModel.inports.bia = (float32)0;
    x2cModel.inports.bib = (float32)0;
    x2cModel.inports.btheta_enc = (int32)0;
    x2cModel.inports.bvdc = (float32)0;
    x2cModel.inports.bw_ref = (float32)0;

    /******************************************************************************************************************/
    /**                                               Link Block Inputs                                              **/
    /******************************************************************************************************************/

    /* Block theta                                                                                                    */
    x2cModel.blocks.sangle.btheta.In1 =
        &x2cModel.inports.btheta_enc;
    x2cModel.blocks.sangle.btheta.Switch =
        &x2cModel.blocks.sinp.bclosed_loop_q.Out;
    x2cModel.blocks.sangle.btheta.In3 =
        &x2cModel.blocks.sangle.btheta_ol.Out;

    /* Block theta_ol                                                                                                 */
    x2cModel.blocks.sangle.btheta_ol.In =
        &x2cModel.blocks.sangle.bw_ref_rl.Out;
    x2cModel.blocks.sangle.btheta_ol.Init =
        &x2cModel.inports.btheta_enc;
    x2cModel.blocks.sangle.btheta_ol.Enable =
        &x2cModel.blocks.sprot.bactive_prev.Out;

    /* Block w_ref_rl                                                                                                 */
    x2cModel.blocks.sangle.bw_ref_rl.In =
        &x2cModel.blocks.sinp.bw_ref_s.Out;
    x2cModel.blocks.sangle.bw_ref_rl.Init =
        &x2cModel.blocks.sspeed.bw_est.Out;
    x2cModel.blocks.sangle.bw_ref_rl.Enable =
        &x2cModel.blocks.sprot.bactive_prev.Out;

    /* Block i_beta                                                                                                   */
    x2cModel.blocks.sclarke.bi_beta.In1 =
        &x2cModel.blocks.sclarke.bia_k.Out;
    x2cModel.blocks.sclarke.bi_beta.In2 =
        &x2cModel.blocks.sclarke.bib_k.Out;

    /* Block ia_k                                                                                                     */
    x2cModel.blocks.sclarke.bia_k.In =
        &x2cModel.blocks.sinp.bia_s.Out;

    /* Block ib_k                                                                                                     */
    x2cModel.blocks.sclarke.bib_k.In =
        &x2cModel.blocks.sinp.bib_s.Out;

    /* Block err_d                                                                                                    */
    x2cModel.blocks.scurr.berr_d.Plus =
        &x2cModel.blocks.sinp.bzero.Out;
    x2cModel.blocks.scurr.berr_d.Minus =
        &x2cModel.blocks.spark.bid.Out;

    /* Block err_q                                                                                                    */
    x2cModel.blocks.scurr.berr_q.Plus =
        &x2cModel.blocks.scurr.sw.bpi.Out;
    x2cModel.blocks.scurr.berr_q.Minus =
        &x2cModel.blocks.spark.biq.Out;

    /* Block ff_d                                                                                                     */
    x2cModel.blocks.scurr.bff_d.In =
        &x2cModel.blocks.scurr.bw_iq.Out;

    /* Block ff_q                                                                                                     */
    x2cModel.blocks.scurr.bff_q.In1 =
        &x2cModel.blocks.scurr.bff_q_l.Out;
    x2cModel.blocks.scurr.bff_q.In2 =
        &x2cModel.blocks.scurr.bff_q_psi.Out;

    /* Block ff_q_l                                                                                                   */
    x2cModel.blocks.scurr.bff_q_l.In =
        &x2cModel.blocks.scurr.bw_id.Out;

    /* Block ff_q_psi                                                                                                 */
    x2cModel.blocks.scurr.bff_q_psi.In =
        &x2cModel.blocks.sspeed.bw_est.Out;

    /* Block pi_d                                                                                                     */
    x2cModel.blocks.scurr.bpi_d.In =
        &x2cModel.blocks.scurr.berr_d.Out;
    x2cModel.blocks.scurr.bpi_d.Init =
        &x2cModel.blocks.sinp.bzero.Out;
    x2cModel.blocks.scurr.bpi_d.max =
        &x2cModel.blocks.scurr.bvmax.Out;
    x2cModel.blocks.scurr.bpi_d.min =
        &x2cModel.blocks.scurr.bvmin.Out;
    x2cModel.blocks.scurr.bpi_d.Enable =
        &x2cModel.blocks.sprot.bactive.Out;

    /* Block pi_q                                                                                                     */
    x2cModel.blocks.scurr.bpi_q.In =
        &x2cModel.blocks.scurr.berr_q.Out;
    x2cModel.blocks.scurr.bpi_q.Init =
        &x2cModel.blocks.sinp.bzero.Out;
    x2cModel.blocks.scurr.bpi_q.max =
        &x2cModel.blocks.scurr.bvmax.Out;
    x2cModel.blocks.scurr.bpi_q.min =
        &x2cModel.blocks.scurr.bvmin.Out;
    x2cModel.blocks.scurr.bpi_q.Enable =
        &x2cModel.blocks.sprot.bactive.Out;

    /* Block vd                                                                                                       */
    x2cModel.blocks.scurr.bvd.In1 =
        &x2cModel.blocks.scurr.bpi_d.Out;
    x2cModel.blocks.scurr.bvd.In2 =
        &x2cModel.blocks.scurr.bff_d.Out;

    /* Block vmax                                                                                                     */
    x2cModel.blocks.scurr.bvmax.In =
        &x2cModel.blocks.sinp.bvdc_s.Out;

    /* Block vmin                                                                                                     */
    x2cModel.blocks.scurr.bvmin.In =
        &x2cModel.blocks.scurr.bvmax.Out;

    /* Block vq                                                                                                       */
    x2cModel.blocks.scurr.bvq.In1 =
        &x2cModel.blocks.scurr.bpi_q.Out;
    x2cModel.blocks.scurr.bvq.In2 =
        &x2cModel.blocks.scurr.bff_q.Out;

    /* Block err                                                                                                      */
    x2cModel.blocks.scurr.sw.berr.Plus =
        &x2cModel.blocks.sangle.bw_ref_rl.Out;
    x2cModel.blocks.scurr.sw.berr.Minus =
        &x2cModel.blocks.sspeed.bw_est.Out;

    /* Block hi                                                                                                       */

    /* Block lo                                                                                                       */

    /* Block pi                                                                                                       */
    x2cModel.blocks.scurr.sw.bpi.In =
        &x2cModel.blocks.scurr.sw.berr.Out;
    x2cModel.blocks.scurr.sw.bpi.Init =
        &x2cModel.blocks.sinp.bzero.Out;
    x2cModel.blocks.scurr.sw.bpi.max =
        &x2cModel.blocks.scurr.sw.bhi.Out;
    x2cModel.blocks.scurr.sw.bpi.min =
        &x2cModel.blocks.scurr.sw.blo.Out;
    x2cModel.blocks.scurr.sw.bpi.Enable =
        &x2cModel.blocks.sprot.bactive.Out;

    /* Block w_id                                                                                                     */
    x2cModel.blocks.scurr.bw_id.In1 =
        &x2cModel.blocks.sspeed.bw_est.Out;
    x2cModel.blocks.scurr.bw_id.In2 =
        &x2cModel.blocks.spark.bid.Out;

    /* Block w_iq                                                                                                     */
    x2cModel.blocks.scurr.bw_iq.In1 =
        &x2cModel.blocks.sspeed.bw_est.Out;
    x2cModel.blocks.scurr.bw_iq.In2 =
        &x2cModel.blocks.spark.biq.Out;

    /* Block duty_a_f                                                                                                 */
    x2cModel.blocks.bduty_a_f.In =
        &x2cModel.blocks.smod.bda.Out;

    /* Block duty_b_f                                                                                                 */
    x2cModel.blocks.bduty_b_f.In =
        &x2cModel.blocks.smod.bdb.Out;

    /* Block duty_c_f                                                                                                 */
    x2cModel.blocks.bduty_c_f.In =
        &x2cModel.blocks.smod.bdc.Out;

    /* Block id_f                                                                                                     */
    x2cModel.blocks.bid_f.In =
        &x2cModel.blocks.spark.bid.Out;

    /* Block closed_loop_q                                                                                            */
    x2cModel.blocks.sinp.bclosed_loop_q.In =
        &x2cModel.inports.bclosed_loop;

    /* Block ia_q                                                                                                     */
    x2cModel.blocks.sinp.bia_q.In =
        &x2cModel.inports.bia;

    /* Block ia_s                                                                                                     */
    x2cModel.blocks.sinp.bia_s.In =
        &x2cModel.blocks.sinp.bia_q.Out;

    /* Block ib_q                                                                                                     */
    x2cModel.blocks.sinp.bib_q.In =
        &x2cModel.inports.bib;

    /* Block ib_s                                                                                                     */
    x2cModel.blocks.sinp.bib_s.In =
        &x2cModel.blocks.sinp.bib_q.Out;

    /* Block vdc_q                                                                                                    */
    x2cModel.blocks.sinp.bvdc_q.In =
        &x2cModel.inports.bvdc;

    /* Block vdc_s                                                                                                    */
    x2cModel.blocks.sinp.bvdc_s.In =
        &x2cModel.blocks.sinp.bvdc_q.Out;

    /* Block w_ref_q                                                                                                  */
    x2cModel.blocks.sinp.bw_ref_q.In =
        &x2cModel.inports.bw_ref;

    /* Block w_ref_s                                                                                                  */
    x2cModel.blocks.sinp.bw_ref_s.In =
        &x2cModel.blocks.sinp.bw_ref_q.Out;

    /* Block zero                                                                                                     */

    /* Block iq_f                                                                                                     */
    x2cModel.blocks.biq_f.In =
        &x2cModel.blocks.spark.biq.Out;

    /* Block a_half                                                                                                   */
    x2cModel.blocks.smod.ba_half.In =
        &x2cModel.blocks.smod.bm_alpha.Out;

    /* Block b_s3                                                                                                     */
    x2cModel.blocks.smod.bb_s3.In =
        &x2cModel.blocks.smod.bm_beta.Out;

    /* Block d_c                                                                                                      */
    x2cModel.blocks.smod.bd_c.In1 =
        &x2cModel.blocks.svlim.bmd.Out;
    x2cModel.blocks.smod.bd_c.In2 =
        &x2cModel.blocks.spark.bcos.Out;

    /* Block d_s                                                                                                      */
    x2cModel.blocks.smod.bd_s.In1 =
        &x2cModel.blocks.svlim.bmd.Out;
    x2cModel.blocks.smod.bd_s.In2 =
        &x2cModel.blocks.spark.bsin.Out;

    /* Block da                                                                                                       */
    x2cModel.blocks.smod.bda.In1 =
        &x2cModel.blocks.smod.bda_sat.Out;
    x2cModel.blocks.smod.bda.Switch =
        &x2cModel.blocks.sprot.bactive_q.Out;
    x2cModel.blocks.smod.bda.In3 =
        &x2cModel.blocks.smod.bhalf.Out;

    /* Block da_raw                                                                                                   */
    x2cModel.blocks.smod.bda_raw.In1 =
        &x2cModel.blocks.smod.bva_k.Out;
    x2cModel.blocks.smod.bda_raw.In2 =
        &x2cModel.blocks.smod.bhalf.Out;

    /* Block da_sat                                                                                                   */
    x2cModel.blocks.smod.bda_sat.In =
        &x2cModel.blocks.smod.bda_raw.Out;

    /* Block db                                                                                                       */
    x2cModel.blocks.smod.bdb.In1 =
        &x2cModel.blocks.smod.bdb_sat.Out;
    x2cModel.blocks.smod.bdb.Switch =
        &x2cModel.blocks.sprot.bactive_q.Out;
    x2cModel.blocks.smod.bdb.In3 =
        &x2cModel.blocks.smod.bhalf.Out;

    /* Block db_raw                                                                                                   */
    x2cModel.blocks.smod.bdb_raw.In1 =
        &x2cModel.blocks.smod.bvb_k.Out;
    x2cModel.blocks.smod.bdb_raw.In2 =
        &x2cModel.blocks.smod.bhalf.Out;

    /* Block db_sat                                                                                                   */
    x2cModel.blocks.smod.bdb_sat.In =
        &x2cModel.blocks.smod.bdb_raw.Out;

    /* Block dc                                                                                                       */
    x2cModel.blocks.smod.bdc.In1 =
        &x2cModel.blocks.smod.bdc_sat.Out;
    x2cModel.blocks.smod.bdc.Switch =
        &x2cModel.blocks.sprot.bactive_q.Out;
    x2cModel.blocks.smod.bdc.In3 =
        &x2cModel.blocks.smod.bhalf.Out;

    /* Block dc_raw                                                                                                   */
    x2cModel.blocks.smod.bdc_raw.In1 =
        &x2cModel.blocks.smod.bvc_k.Out;
    x2cModel.blocks.smod.bdc_raw.In2 =
        &x2cModel.blocks.smod.bhalf.Out;

    /* Block dc_sat                                                                                                   */
    x2cModel.blocks.smod.bdc_sat.In =
        &x2cModel.blocks.smod.bdc_raw.Out;

    /* Block half                                                                                                     */

    /* Block m_alpha                                                                                                  */
    x2cModel.blocks.smod.bm_alpha.Plus =
        &x2cModel.blocks.smod.bd_c.Out;
    x2cModel.blocks.smod.bm_alpha.Minus =
        &x2cModel.blocks.smod.bq_s.Out;

    /* Block m_beta                                                                                                   */
    x2cModel.blocks.smod.bm_beta.In1 =
        &x2cModel.blocks.smod.bd_s.Out;
    x2cModel.blocks.smod.bm_beta.In2 =
        &x2cModel.blocks.smod.bq_c.Out;

    /* Block max_ab                                                                                                   */
    x2cModel.blocks.smod.bmax_ab.In1 =
        &x2cModel.blocks.smod.bm_alpha.Out;
    x2cModel.blocks.smod.bmax_ab.In2 =
        &x2cModel.blocks.smod.bvb.Out;

    /* Block mid                                                                                                      */
    x2cModel.blocks.smod.bmid.In1 =
        &x2cModel.blocks.smod.bvmax_ph.Out;
    x2cModel.blocks.smod.bmid.In2 =
        &x2cModel.blocks.smod.bvmin_ph.Out;

    /* Block min_ab                                                                                                   */
    x2cModel.blocks.smod.bmin_ab.In1 =
        &x2cModel.blocks.smod.bm_alpha.Out;
    x2cModel.blocks.smod.bmin_ab.In2 =
        &x2cModel.blocks.smod.bvb.Out;

    /* Block offset                                                                                                   */
    x2cModel.blocks.smod.boffset.In =
        &x2cModel.blocks.smod.bmid.Out;

    /* Block q_c                                                                                                      */
    x2cModel.blocks.smod.bq_c.In1 =
        &x2cModel.blocks.svlim.bmq.Out;
    x2cModel.blocks.smod.bq_c.In2 =
        &x2cModel.blocks.spark.bcos.Out;

    /* Block q_s                                                                                                      */
    x2cModel.blocks.smod.bq_s.In1 =
        &x2cModel.blocks.svlim.bmq.Out;
    x2cModel.blocks.smod.bq_s.In2 =
        &x2cModel.blocks.spark.bsin.Out;

    /* Block va_k                                                                                                     */
    x2cModel.blocks.smod.bva_k.In =
        &x2cModel.blocks.smod.bva_zs.Out;

    /* Block va_zs                                                                                                    */
    x2cModel.blocks.smod.bva_zs.In1 =
        &x2cModel.blocks.smod.bm_alpha.Out;
    x2cModel.blocks.smod.bva_zs.In2 =
        &x2cModel.blocks.smod.boffset.Out;

    /* Block vb                                                                                                       */
    x2cModel.blocks.smod.bvb.In1 =
        &x2cModel.blocks.smod.ba_half.Out;
    x2cModel.blocks.smod.bvb.In2 =
        &x2cModel.blocks.smod.bb_s3.Out;

    /* Block vb_k                                                                                                     */
    x2cModel.blocks.smod.bvb_k.In =
        &x2cModel.blocks.smod.bvb_zs.Out;

    /* Block vb_zs                                                                                                    */
    x2cModel.blocks.smod.bvb_zs.In1 =
        &x2cModel.blocks.smod.bvb.Out;
    x2cModel.blocks.smod.bvb_zs.In2 =
        &x2cModel.blocks.smod.boffset.Out;

    /* Block vc                                                                                                       */
    x2cModel.blocks.smod.bvc.Plus =
        &x2cModel.blocks.smod.ba_half.Out;
    x2cModel.blocks.smod.bvc.Minus =
        &x2cModel.blocks.smod.bb_s3.Out;

    /* Block vc_k                                                                                                     */
    x2cModel.blocks.smod.bvc_k.In =
        &x2cModel.blocks.smod.bvc_zs.Out;

    /* Block vc_zs                                                                                                    */
    x2cModel.blocks.smod.bvc_zs.In1 =
        &x2cModel.blocks.smod.bvc.Out;
    x2cModel.blocks.smod.bvc_zs.In2 =
        &x2cModel.blocks.smod.boffset.Out;

    /* Block vmax_ph                                                                                                  */
    x2cModel.blocks.smod.bvmax_ph.In1 =
        &x2cModel.blocks.smod.bmax_ab.Out;
    x2cModel.blocks.smod.bvmax_ph.In2 =
        &x2cModel.blocks.smod.bvc.Out;

    /* Block vmin_ph                                                                                                  */
    x2cModel.blocks.smod.bvmin_ph.In1 =
        &x2cModel.blocks.smod.bmin_ab.Out;
    x2cModel.blocks.smod.bvmin_ph.In2 =
        &x2cModel.blocks.smod.bvc.Out;

    /* Block a_c                                                                                                      */
    x2cModel.blocks.spark.ba_c.In1 =
        &x2cModel.blocks.sinp.bia_s.Out;
    x2cModel.blocks.spark.ba_c.In2 =
        &x2cModel.blocks.spark.bcos.Out;

    /* Block a_s                                                                                                      */
    x2cModel.blocks.spark.ba_s.In1 =
        &x2cModel.blocks.sinp.bia_s.Out;
    x2cModel.blocks.spark.ba_s.In2 =
        &x2cModel.blocks.spark.bsin.Out;

    /* Block b_c                                                                                                      */
    x2cModel.blocks.spark.bb_c.In1 =
        &x2cModel.blocks.sclarke.bi_beta.Out;
    x2cModel.blocks.spark.bb_c.In2 =
        &x2cModel.blocks.spark.bcos.Out;

    /* Block b_s                                                                                                      */
    x2cModel.blocks.spark.bb_s.In1 =
        &x2cModel.blocks.sclarke.bi_beta.Out;
    x2cModel.blocks.spark.bb_s.In2 =
        &x2cModel.blocks.spark.bsin.Out;

    /* Block cos                                                                                                      */
    x2cModel.blocks.spark.bcos.In =
        &x2cModel.blocks.sangle.btheta.Out;

    /* Block id                                                                                                       */
    x2cModel.blocks.spark.bid.In1 =
        &x2cModel.blocks.spark.ba_c.Out;
    x2cModel.blocks.spark.bid.In2 =
        &x2cModel.blocks.spark.bb_s.Out;

    /* Block iq                                                                                                       */
    x2cModel.blocks.spark.biq.Plus =
        &x2cModel.blocks.spark.bb_c.Out;
    x2cModel.blocks.spark.biq.Minus =
        &x2cModel.blocks.spark.ba_s.Out;

    /* Block sin                                                                                                      */
    x2cModel.blocks.spark.bsin.In =
        &x2cModel.blocks.sangle.btheta.Out;

    /* Block active                                                                                                   */
    x2cModel.blocks.sprot.bactive.In1 =
        &x2cModel.inports.benable;
    x2cModel.blocks.sprot.bactive.In2 =
        &x2cModel.blocks.sprot.bnfault.Out;

    /* Block active_prev                                                                                              */
    x2cModel.blocks.sprot.bactive_prev.In1 =
        &x2cModel.inports.benable;
    x2cModel.blocks.sprot.bactive_prev.In2 =
        &x2cModel.blocks.sprot.bnfault_prev.Out;

    /* Block active_q                                                                                                 */
    x2cModel.blocks.sprot.bactive_q.In =
        &x2cModel.blocks.sprot.bactive.Out;

    /* Block fault                                                                                                    */
    x2cModel.blocks.sprot.bfault.In1 =
        &x2cModel.inports.benable;
    x2cModel.blocks.sprot.bfault.In2 =
        &x2cModel.blocks.sprot.bover_or_latched.Out;

    /* Block fault_prev                                                                                               */
    x2cModel.blocks.sprot.bfault_prev.In =
        &x2cModel.blocks.sprot.bfault.Out;

    /* Block i_mag                                                                                                    */
    x2cModel.blocks.sprot.bi_mag.u1 =
        &x2cModel.blocks.spark.bid.Out;
    x2cModel.blocks.sprot.bi_mag.u2 =
        &x2cModel.blocks.spark.biq.Out;

    /* Block nfault                                                                                                   */
    x2cModel.blocks.sprot.bnfault.In =
        &x2cModel.blocks.sprot.bfault.Out;

    /* Block nfault_prev                                                                                              */
    x2cModel.blocks.sprot.bnfault_prev.In =
        &x2cModel.blocks.sprot.bfault_prev.Out;

    /* Block one                                                                                                      */

    /* Block over                                                                                                     */
    x2cModel.blocks.sprot.bover.In =
        &x2cModel.blocks.sprot.bover_q.Out;

    /* Block over_or_latched                                                                                          */
    x2cModel.blocks.sprot.bover_or_latched.In1 =
        &x2cModel.blocks.sprot.bover.Out;
    x2cModel.blocks.sprot.bover_or_latched.In2 =
        &x2cModel.blocks.sprot.bfault_prev.Out;

    /* Block over_q                                                                                                   */
    x2cModel.blocks.sprot.bover_q.In1 =
        &x2cModel.blocks.sprot.bone.Out;
    x2cModel.blocks.sprot.bover_q.Switch =
        &x2cModel.blocks.sprot.bi_mag.Out;
    x2cModel.blocks.sprot.bover_q.In3 =
        &x2cModel.blocks.sinp.bzero.Out;

    /* Block dtheta                                                                                                   */
    x2cModel.blocks.sspeed.bdtheta.Plus =
        &x2cModel.inports.btheta_enc;
    x2cModel.blocks.sspeed.bdtheta.Minus =
        &x2cModel.blocks.sspeed.btheta_z.Out;

    /* Block dtheta_ok                                                                                                */
    x2cModel.blocks.sspeed.bdtheta_ok.In1 =
        &x2cModel.blocks.sspeed.bdtheta.Out;
    x2cModel.blocks.sspeed.bdtheta_ok.Switch =
        &x2cModel.blocks.sspeed.bstarted_q.Out;
    x2cModel.blocks.sspeed.bdtheta_ok.In3 =
        &x2cModel.blocks.sinp.bzero.Out;

    /* Block one                                                                                                      */

    /* Block started                                                                                                  */
    x2cModel.blocks.sspeed.bstarted.In =
        &x2cModel.blocks.sspeed.bone.Out;

    /* Block started_q                                                                                                */
    x2cModel.blocks.sspeed.bstarted_q.In =
        &x2cModel.blocks.sspeed.bstarted.Out;

    /* Block theta_z                                                                                                  */
    x2cModel.blocks.sspeed.btheta_z.In =
        &x2cModel.inports.btheta_enc;

    /* Block w_est                                                                                                    */
    x2cModel.blocks.sspeed.bw_est.In =
        &x2cModel.blocks.sspeed.bw_raw.Out;

    /* Block w_raw                                                                                                    */
    x2cModel.blocks.sspeed.bw_raw.In =
        &x2cModel.blocks.sspeed.bdtheta_ok.Out;

    /* Block md                                                                                                       */
    x2cModel.blocks.svlim.bmd.Num =
        &x2cModel.blocks.svlim.bvd_l.Out;
    x2cModel.blocks.svlim.bmd.Den =
        &x2cModel.blocks.scurr.bvmax.Out;

    /* Block mq                                                                                                       */
    x2cModel.blocks.svlim.bmq.Num =
        &x2cModel.blocks.svlim.bvq_l.Out;
    x2cModel.blocks.svlim.bmq.Den =
        &x2cModel.blocks.scurr.bvmax.Out;

    /* Block scale                                                                                                    */
    x2cModel.blocks.svlim.bscale.Num =
        &x2cModel.blocks.scurr.bvmax.Out;
    x2cModel.blocks.svlim.bscale.Den =
        &x2cModel.blocks.svlim.bv_mag.Out;

    /* Block v_mag                                                                                                    */
    x2cModel.blocks.svlim.bv_mag.u1 =
        &x2cModel.blocks.scurr.bvd.Out;
    x2cModel.blocks.svlim.bv_mag.u2 =
        &x2cModel.blocks.scurr.bvq.Out;

    /* Block vd_l                                                                                                     */
    x2cModel.blocks.svlim.bvd_l.In1 =
        &x2cModel.blocks.scurr.bvd.Out;
    x2cModel.blocks.svlim.bvd_l.In2 =
        &x2cModel.blocks.svlim.bscale.Out;

    /* Block vq_l                                                                                                     */
    x2cModel.blocks.svlim.bvq_l.In1 =
        &x2cModel.blocks.scurr.bvq.Out;
    x2cModel.blocks.svlim.bvq_l.In2 =
        &x2cModel.blocks.svlim.bscale.Out;

    /* Block w_est_f                                                                                                  */
    x2cModel.blocks.bw_est_f.In =
        &x2cModel.blocks.sspeed.bw_est.Out;

    /******************************************************************************************************************/
    /**                                                 Link Outports                                                **/
    /******************************************************************************************************************/
    x2cModel.outports.bo_duty_a =
        &x2cModel.blocks.bduty_a_f.Out;
    x2cModel.outports.bo_duty_b =
        &x2cModel.blocks.bduty_b_f.Out;
    x2cModel.outports.bo_duty_c =
        &x2cModel.blocks.bduty_c_f.Out;
    x2cModel.outports.bo_fault =
        &x2cModel.blocks.sprot.bfault.Out;
    x2cModel.outports.bo_id =
        &x2cModel.blocks.bid_f.Out;
    x2cModel.outports.bo_iq =
        &x2cModel.blocks.biq_f.Out;
    x2cModel.outports.bo_w_est =
        &x2cModel.blocks.bw_est_f.Out;

    /******************************************************************************************************************/
    /**                                           Run Block Init Functions                                           **/
    /******************************************************************************************************************/
    AutoSwitch_FiP32_Init(&x2cModel.blocks.sangle.btheta);
    uI_FiP32_Init(&x2cModel.blocks.sangle.btheta_ol);
    RateLimiter_FiP32_Init(&x2cModel.blocks.sangle.bw_ref_rl);
    Add_FiP32_Init(&x2cModel.blocks.sclarke.bi_beta);
    Gain_FiP32_Init(&x2cModel.blocks.sclarke.bia_k);
    Gain_FiP32_Init(&x2cModel.blocks.sclarke.bib_k);
    Sub_FiP32_Init(&x2cModel.blocks.scurr.berr_d);
    Sub_FiP32_Init(&x2cModel.blocks.scurr.berr_q);
    Gain_FiP32_Init(&x2cModel.blocks.scurr.bff_d);
    Add_FiP32_Init(&x2cModel.blocks.scurr.bff_q);
    Gain_FiP32_Init(&x2cModel.blocks.scurr.bff_q_l);
    Gain_FiP32_Init(&x2cModel.blocks.scurr.bff_q_psi);
    PILimit_FiP32_Init(&x2cModel.blocks.scurr.bpi_d);
    PILimit_FiP32_Init(&x2cModel.blocks.scurr.bpi_q);
    Add_FiP32_Init(&x2cModel.blocks.scurr.bvd);
    Gain_FiP32_Init(&x2cModel.blocks.scurr.bvmax);
    Negation_FiP32_Init(&x2cModel.blocks.scurr.bvmin);
    Add_FiP32_Init(&x2cModel.blocks.scurr.bvq);
    Sub_FiP32_Init(&x2cModel.blocks.scurr.sw.berr);
    Constant_FiP32_Init(&x2cModel.blocks.scurr.sw.bhi);
    Constant_FiP32_Init(&x2cModel.blocks.scurr.sw.blo);
    PILimit_FiP32_Init(&x2cModel.blocks.scurr.sw.bpi);
    Mult_FiP32_Init(&x2cModel.blocks.scurr.bw_id);
    Mult_FiP32_Init(&x2cModel.blocks.scurr.bw_iq);
    Int2Real_FiP32_Float32_Init(&x2cModel.blocks.bduty_a_f);
    Int2Real_FiP32_Float32_Init(&x2cModel.blocks.bduty_b_f);
    Int2Real_FiP32_Float32_Init(&x2cModel.blocks.bduty_c_f);
    Int2Real_FiP32_Float32_Init(&x2cModel.blocks.bid_f);
    TypeConv_Bool_FiP32_Init(&x2cModel.blocks.sinp.bclosed_loop_q);
    Real2Int_Float32_FiP32_Init(&x2cModel.blocks.sinp.bia_q);
    Saturation_FiP32_Init(&x2cModel.blocks.sinp.bia_s);
    Real2Int_Float32_FiP32_Init(&x2cModel.blocks.sinp.bib_q);
    Saturation_FiP32_Init(&x2cModel.blocks.sinp.bib_s);
    Real2Int_Float32_FiP32_Init(&x2cModel.blocks.sinp.bvdc_q);
    Saturation_FiP32_Init(&x2cModel.blocks.sinp.bvdc_s);
    Real2Int_Float32_FiP32_Init(&x2cModel.blocks.sinp.bw_ref_q);
    Saturation_FiP32_Init(&x2cModel.blocks.sinp.bw_ref_s);
    Constant_FiP32_Init(&x2cModel.blocks.sinp.bzero);
    Int2Real_FiP32_Float32_Init(&x2cModel.blocks.biq_f);
    Gain_FiP32_Init(&x2cModel.blocks.smod.ba_half);
    Gain_FiP32_Init(&x2cModel.blocks.smod.bb_s3);
    Mult_FiP32_Init(&x2cModel.blocks.smod.bd_c);
    Mult_FiP32_Init(&x2cModel.blocks.smod.bd_s);
    AutoSwitch_FiP32_Init(&x2cModel.blocks.smod.bda);
    Add_FiP32_Init(&x2cModel.blocks.smod.bda_raw);
    Saturation_FiP32_Init(&x2cModel.blocks.smod.bda_sat);
    AutoSwitch_FiP32_Init(&x2cModel.blocks.smod.bdb);
    Add_FiP32_Init(&x2cModel.blocks.smod.bdb_raw);
    Saturation_FiP32_Init(&x2cModel.blocks.smod.bdb_sat);
    AutoSwitch_FiP32_Init(&x2cModel.blocks.smod.bdc);
    Add_FiP32_Init(&x2cModel.blocks.smod.bdc_raw);
    Saturation_FiP32_Init(&x2cModel.blocks.smod.bdc_sat);
    Constant_FiP32_Init(&x2cModel.blocks.smod.bhalf);
    Sub_FiP32_Init(&x2cModel.blocks.smod.bm_alpha);
    Add_FiP32_Init(&x2cModel.blocks.smod.bm_beta);
    Maximum_FiP32_Init(&x2cModel.blocks.smod.bmax_ab);
    Add_FiP32_Init(&x2cModel.blocks.smod.bmid);
    Minimum_FiP32_Init(&x2cModel.blocks.smod.bmin_ab);
    Gain_FiP32_Init(&x2cModel.blocks.smod.boffset);
    Mult_FiP32_Init(&x2cModel.blocks.smod.bq_c);
    Mult_FiP32_Init(&x2cModel.blocks.smod.bq_s);
    Gain_FiP32_Init(&x2cModel.blocks.smod.bva_k);
    Add_FiP32_Init(&x2cModel.blocks.smod.bva_zs);
    Add_FiP32_Init(&x2cModel.blocks.smod.bvb);
    Gain_FiP32_Init(&x2cModel.blocks.smod.bvb_k);
    Add_FiP32_Init(&x2cModel.blocks.smod.bvb_zs);
    Sub_FiP32_Init(&x2cModel.blocks.smod.bvc);
    Gain_FiP32_Init(&x2cModel.blocks.smod.bvc_k);
    Add_FiP32_Init(&x2cModel.blocks.smod.bvc_zs);
    Maximum_FiP32_Init(&x2cModel.blocks.smod.bvmax_ph);
    Minimum_FiP32_Init(&x2cModel.blocks.smod.bvmin_ph);
    Mult_FiP32_Init(&x2cModel.blocks.spark.ba_c);
    Mult_FiP32_Init(&x2cModel.blocks.spark.ba_s);
    Mult_FiP32_Init(&x2cModel.blocks.spark.bb_c);
    Mult_FiP32_Init(&x2cModel.blocks.spark.bb_s);
    Cos_FiP32_Init(&x2cModel.blocks.spark.bcos);
    Add_FiP32_Init(&x2cModel.blocks.spark.bid);
    Sub_FiP32_Init(&x2cModel.blocks.spark.biq);
    Sin_FiP32_Init(&x2cModel.blocks.spark.bsin);
    And_Bool_Init(&x2cModel.blocks.sprot.bactive);
    And_Bool_Init(&x2cModel.blocks.sprot.bactive_prev);
    TypeConv_Bool_FiP32_Init(&x2cModel.blocks.sprot.bactive_q);
    And_Bool_Init(&x2cModel.blocks.sprot.bfault);
    LoopBreaker_Bool_Init(&x2cModel.blocks.sprot.bfault_prev);
    L2Norm_FiP32_Init(&x2cModel.blocks.sprot.bi_mag);
    Not_Bool_Init(&x2cModel.blocks.sprot.bnfault);
    Not_Bool_Init(&x2cModel.blocks.sprot.bnfault_prev);
    Constant_FiP32_Init(&x2cModel.blocks.sprot.bone);
    TypeConv_FiP32_Bool_Init(&x2cModel.blocks.sprot.bover);
    Or_Bool_Init(&x2cModel.blocks.sprot.bover_or_latched);
    AutoSwitch_FiP32_Init(&x2cModel.blocks.sprot.bover_q);
    uSub_FiP32_Init(&x2cModel.blocks.sspeed.bdtheta);
    AutoSwitch_FiP32_Init(&x2cModel.blocks.sspeed.bdtheta_ok);
    Constant_Bool_Init(&x2cModel.blocks.sspeed.bone);
    Delay_Bool_Init(&x2cModel.blocks.sspeed.bstarted);
    TypeConv_Bool_FiP32_Init(&x2cModel.blocks.sspeed.bstarted_q);
    Delay_FiP32_Init(&x2cModel.blocks.sspeed.btheta_z);
    PT1_FiP32_Init(&x2cModel.blocks.sspeed.bw_est);
    Gain_FiP32_Init(&x2cModel.blocks.sspeed.bw_raw);
    Div_FiP32_Init(&x2cModel.blocks.svlim.bmd);
    Div_FiP32_Init(&x2cModel.blocks.svlim.bmq);
    Div_FiP32_Init(&x2cModel.blocks.svlim.bscale);
    L2Norm_FiP32_Init(&x2cModel.blocks.svlim.bv_mag);
    Mult_FiP32_Init(&x2cModel.blocks.svlim.bvd_l);
    Mult_FiP32_Init(&x2cModel.blocks.svlim.bvq_l);
    Int2Real_FiP32_Float32_Init(&x2cModel.blocks.bw_est_f);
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
    LoopBreaker_Bool_Update(&x2cModel.blocks.sprot.bfault_prev);
    Delay_Bool_Update(&x2cModel.blocks.sspeed.bstarted);
    Real2Int_Float32_FiP32_Update(&x2cModel.blocks.sinp.bvdc_q);
    TypeConv_Bool_FiP32_Update(&x2cModel.blocks.sspeed.bstarted_q);
    Saturation_FiP32_Update(&x2cModel.blocks.sinp.bvdc_s);
    Gain_FiP32_Update(&x2cModel.blocks.scurr.bvmax);
    Real2Int_Float32_FiP32_Update(&x2cModel.blocks.sinp.bw_ref_q);
    Negation_FiP32_Update(&x2cModel.blocks.scurr.bvmin);
    Saturation_FiP32_Update(&x2cModel.blocks.sinp.bw_ref_s);
    Real2Int_Float32_FiP32_Update(&x2cModel.blocks.sinp.bib_q);
    TypeConv_Bool_FiP32_Update(&x2cModel.blocks.sinp.bclosed_loop_q);
    Saturation_FiP32_Update(&x2cModel.blocks.sinp.bib_s);
    Gain_FiP32_Update(&x2cModel.blocks.sclarke.bib_k);
    Real2Int_Float32_FiP32_Update(&x2cModel.blocks.sinp.bia_q);
    Delay_FiP32_Update(&x2cModel.blocks.sspeed.btheta_z);
    Saturation_FiP32_Update(&x2cModel.blocks.sinp.bia_s);
    uSub_FiP32_Update(&x2cModel.blocks.sspeed.bdtheta);
    Gain_FiP32_Update(&x2cModel.blocks.sclarke.bia_k);
    AutoSwitch_FiP32_Update(&x2cModel.blocks.sspeed.bdtheta_ok);
    Add_FiP32_Update(&x2cModel.blocks.sclarke.bi_beta);
    Gain_FiP32_Update(&x2cModel.blocks.sspeed.bw_raw);
    PT1_FiP32_Update(&x2cModel.blocks.sspeed.bw_est);
    Gain_FiP32_Update(&x2cModel.blocks.scurr.bff_q_psi);
    Int2Real_FiP32_Float32_Update(&x2cModel.blocks.bw_est_f);
    Not_Bool_Update(&x2cModel.blocks.sprot.bnfault_prev);
    And_Bool_Update(&x2cModel.blocks.sprot.bactive_prev);
    RateLimiter_FiP32_Update(&x2cModel.blocks.sangle.bw_ref_rl);
    uI_FiP32_Update(&x2cModel.blocks.sangle.btheta_ol);
    Sub_FiP32_Update(&x2cModel.blocks.scurr.sw.berr);
    AutoSwitch_FiP32_Update(&x2cModel.blocks.sangle.btheta);
    Cos_FiP32_Update(&x2cModel.blocks.spark.bcos);
    Sin_FiP32_Update(&x2cModel.blocks.spark.bsin);
    Mult_FiP32_Update(&x2cModel.blocks.spark.ba_c);
    Mult_FiP32_Update(&x2cModel.blocks.spark.ba_s);
    Mult_FiP32_Update(&x2cModel.blocks.spark.bb_c);
    Mult_FiP32_Update(&x2cModel.blocks.spark.bb_s);
    Add_FiP32_Update(&x2cModel.blocks.spark.bid);
    Sub_FiP32_Update(&x2cModel.blocks.spark.biq);
    Sub_FiP32_Update(&x2cModel.blocks.scurr.berr_d);
    Mult_FiP32_Update(&x2cModel.blocks.scurr.bw_id);
    Mult_FiP32_Update(&x2cModel.blocks.scurr.bw_iq);
    Int2Real_FiP32_Float32_Update(&x2cModel.blocks.bid_f);
    Int2Real_FiP32_Float32_Update(&x2cModel.blocks.biq_f);
    L2Norm_FiP32_Update(&x2cModel.blocks.sprot.bi_mag);
    Gain_FiP32_Update(&x2cModel.blocks.scurr.bff_d);
    Gain_FiP32_Update(&x2cModel.blocks.scurr.bff_q_l);
    AutoSwitch_FiP32_Update(&x2cModel.blocks.sprot.bover_q);
    Add_FiP32_Update(&x2cModel.blocks.scurr.bff_q);
    TypeConv_FiP32_Bool_Update(&x2cModel.blocks.sprot.bover);
    Or_Bool_Update(&x2cModel.blocks.sprot.bover_or_latched);
    And_Bool_Update(&x2cModel.blocks.sprot.bfault);
    Not_Bool_Update(&x2cModel.blocks.sprot.bnfault);
    And_Bool_Update(&x2cModel.blocks.sprot.bactive);
    PILimit_FiP32_Update(&x2cModel.blocks.scurr.bpi_d);
    PILimit_FiP32_Update(&x2cModel.blocks.scurr.sw.bpi);
    TypeConv_Bool_FiP32_Update(&x2cModel.blocks.sprot.bactive_q);
    Sub_FiP32_Update(&x2cModel.blocks.scurr.berr_q);
    Add_FiP32_Update(&x2cModel.blocks.scurr.bvd);
    PILimit_FiP32_Update(&x2cModel.blocks.scurr.bpi_q);
    Add_FiP32_Update(&x2cModel.blocks.scurr.bvq);
    L2Norm_FiP32_Update(&x2cModel.blocks.svlim.bv_mag);
    Div_FiP32_Update(&x2cModel.blocks.svlim.bscale);
    Mult_FiP32_Update(&x2cModel.blocks.svlim.bvd_l);
    Mult_FiP32_Update(&x2cModel.blocks.svlim.bvq_l);
    Div_FiP32_Update(&x2cModel.blocks.svlim.bmd);
    Div_FiP32_Update(&x2cModel.blocks.svlim.bmq);
    Mult_FiP32_Update(&x2cModel.blocks.smod.bd_c);
    Mult_FiP32_Update(&x2cModel.blocks.smod.bd_s);
    Mult_FiP32_Update(&x2cModel.blocks.smod.bq_c);
    Mult_FiP32_Update(&x2cModel.blocks.smod.bq_s);
    Sub_FiP32_Update(&x2cModel.blocks.smod.bm_alpha);
    Add_FiP32_Update(&x2cModel.blocks.smod.bm_beta);
    Gain_FiP32_Update(&x2cModel.blocks.smod.ba_half);
    Gain_FiP32_Update(&x2cModel.blocks.smod.bb_s3);
    Add_FiP32_Update(&x2cModel.blocks.smod.bvb);
    Sub_FiP32_Update(&x2cModel.blocks.smod.bvc);
    Maximum_FiP32_Update(&x2cModel.blocks.smod.bmax_ab);
    Minimum_FiP32_Update(&x2cModel.blocks.smod.bmin_ab);
    Maximum_FiP32_Update(&x2cModel.blocks.smod.bvmax_ph);
    Minimum_FiP32_Update(&x2cModel.blocks.smod.bvmin_ph);
    Add_FiP32_Update(&x2cModel.blocks.smod.bmid);
    Gain_FiP32_Update(&x2cModel.blocks.smod.boffset);
    Add_FiP32_Update(&x2cModel.blocks.smod.bva_zs);
    Add_FiP32_Update(&x2cModel.blocks.smod.bvb_zs);
    Add_FiP32_Update(&x2cModel.blocks.smod.bvc_zs);
    Gain_FiP32_Update(&x2cModel.blocks.smod.bva_k);
    Gain_FiP32_Update(&x2cModel.blocks.smod.bvb_k);
    Gain_FiP32_Update(&x2cModel.blocks.smod.bvc_k);
    Add_FiP32_Update(&x2cModel.blocks.smod.bda_raw);
    Add_FiP32_Update(&x2cModel.blocks.smod.bdb_raw);
    Add_FiP32_Update(&x2cModel.blocks.smod.bdc_raw);
    Saturation_FiP32_Update(&x2cModel.blocks.smod.bda_sat);
    Saturation_FiP32_Update(&x2cModel.blocks.smod.bdb_sat);
    Saturation_FiP32_Update(&x2cModel.blocks.smod.bdc_sat);
    AutoSwitch_FiP32_Update(&x2cModel.blocks.smod.bda);
    AutoSwitch_FiP32_Update(&x2cModel.blocks.smod.bdb);
    AutoSwitch_FiP32_Update(&x2cModel.blocks.smod.bdc);
    Int2Real_FiP32_Float32_Update(&x2cModel.blocks.bduty_a_f);
    Int2Real_FiP32_Float32_Update(&x2cModel.blocks.bduty_b_f);
    Int2Real_FiP32_Float32_Update(&x2cModel.blocks.bduty_c_f);
    Scope_Main_Update(&x2cScope);
}

