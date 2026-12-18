#include "x2c_foc_mbd_helper.h"

#include "TableStruct.h"
#include "X2C.h"

volatile tTableStruct TheTableStruct;
volatile tTableStruct *TableStruct = &TheTableStruct;

#define M (x2cModel.blocks)

void mbd_foc_init(void)
{
    initTableStruct();
    X2C_Init();
}

void mbd_foc_step(const foc_ctrl_in_t *in, foc_ctrl_out_t *out)
{
    x2cModel.inports.bia = in->ia;
    x2cModel.inports.bib = in->ib;
    x2cModel.inports.bvdc = in->vdc;
    x2cModel.inports.bw_ref = in->w_ref;
    x2cModel.inports.btheta_enc = in->theta_enc;
    x2cModel.inports.benable = in->enable != 0u;
    x2cModel.inports.bclosed_loop = in->closed_loop != 0u;

    X2C_Update();

    out->duty_a = *x2cModel.outports.bo_duty_a;
    out->duty_b = *x2cModel.outports.bo_duty_b;
    out->duty_c = *x2cModel.outports.bo_duty_c;
    out->id = *x2cModel.outports.bo_id;
    out->iq = *x2cModel.outports.bo_iq;
    out->w_est = *x2cModel.outports.bo_w_est;
    out->fault = *x2cModel.outports.bo_fault ? 1u : 0u;
}

void mbd_foc_set_state(const mbd_foc_state_t *s)
{
    M.sprot.bfault.Out = s->fault;
    M.sspeed.bstarted.In_old = s->primed;
    M.sspeed.btheta_z.In_old = s->theta_prev;
    M.sspeed.bw_est.in_old = s->raw_prev;
    M.sspeed.bw_est.Out = s->speed;
    M.sangle.bw_ref_rl.Out = s->ramp;
    M.sangle.bw_ref_rl.enable_old = s->rl_enable_old;
    M.sangle.btheta_ol.enable_old = s->ol_enable_old;
    M.sangle.btheta_ol.i_old = s->phase;
    M.scurr.sw.bpi.i_old = s->speed_i;
    M.scurr.sw.bpi.enable_old = s->speed_en;
    M.scurr.bpi_d.i_old = s->d_i;
    M.scurr.bpi_d.enable_old = s->d_en;
    M.scurr.bpi_q.i_old = s->q_i;
    M.scurr.bpi_q.enable_old = s->q_en;
}

void mbd_foc_get_state(mbd_foc_state_t *s)
{
    s->fault = M.sprot.bfault.Out;
    s->primed = M.sspeed.bstarted.In_old;
    s->theta_prev = M.sspeed.btheta_z.In_old;
    s->raw_prev = M.sspeed.bw_est.in_old;
    s->speed = M.sspeed.bw_est.Out;
    s->ramp = M.sangle.bw_ref_rl.Out;
    s->rl_enable_old = M.sangle.bw_ref_rl.enable_old;
    s->ol_enable_old = M.sangle.btheta_ol.enable_old;
    s->phase = M.sangle.btheta_ol.i_old;
    s->speed_i = M.scurr.sw.bpi.i_old;
    s->speed_en = M.scurr.sw.bpi.enable_old;
    s->d_i = M.scurr.bpi_d.i_old;
    s->d_en = M.scurr.bpi_d.enable_old;
    s->q_i = M.scurr.bpi_q.i_old;
    s->q_en = M.scurr.bpi_q.enable_old;
}
