/*
 * Base case of the hand-code / X2C bisimulation: after power-on
 * (foc_ctrl_init() and X2C_Init()) the two controllers' states are coupled
 * (test/cbmc/include/foc_state_map.h). With the foc_1x step proofs this gives
 * output equivalence at every step.
 *
 * Also checks that the three Real2Int scales the input contract is stated with
 * (the hand code's foc_tuning.h) are the generated model's.
 */
#include <assert.h>

#include "foc_ctrl.c"

#include "foc_contract.h"
#include "foc_state_map.h"

#include "X2C.h"

void harness(void)
{
    mbd_foc_state_t mbd;

    mbd_foc_init();
    foc_ctrl_init();

    mbd_foc_get_state(&mbd);

    assert(foc_all_coupled(&mbd));

    assert(x2cModel.blocks.sinp.bia_q.scale == FOC_CURRENT_TO_Q31);
    assert(x2cModel.blocks.sinp.bib_q.scale == FOC_CURRENT_TO_Q31);
    assert(x2cModel.blocks.sinp.bvdc_q.scale == FOC_VOLTAGE_TO_Q31);
    assert(x2cModel.blocks.sinp.bw_ref_q.scale == FOC_SPEED_TO_Q31);

    /* The assumptions of foc_03_pi_block, on the generated parameters of all three PI blocks (Init is the constant 0
     * block, no init handling, Ki Ts is a Q31 number) and the hand code's gains being the generated ones. */
    assert(x2cModel.blocks.sinp.bzero.Out == 0);
    assert(x2cModel.blocks.scurr.bpi_d.Init == &x2cModel.blocks.sinp.bzero.Out);
    assert(x2cModel.blocks.scurr.bpi_q.Init == &x2cModel.blocks.sinp.bzero.Out);
    assert(x2cModel.blocks.scurr.sw.bpi.Init == &x2cModel.blocks.sinp.bzero.Out);
    assert(x2cModel.blocks.scurr.bpi_d.initHandling == 0u);
    assert(x2cModel.blocks.scurr.bpi_q.initHandling == 0u);
    assert(x2cModel.blocks.scurr.sw.bpi.initHandling == 0u);
    assert(x2cModel.blocks.scurr.bpi_d.sfrb0 == 31u);
    assert(x2cModel.blocks.scurr.bpi_q.sfrb0 == 31u);
    assert(x2cModel.blocks.scurr.sw.bpi.sfrb0 == 31u);
    assert(x2cModel.blocks.scurr.bpi_d.b0 == FOC_CURRENT_KI_TS);
    assert(x2cModel.blocks.scurr.bpi_q.b0 == FOC_CURRENT_KI_TS);
    assert(x2cModel.blocks.scurr.bpi_d.b1 == FOC_CURRENT_KP);
    assert(x2cModel.blocks.scurr.bpi_q.b1 == FOC_CURRENT_KP);
    assert(x2cModel.blocks.scurr.bpi_d.sfrb1 == FOC_CURRENT_KP_SHIFT);
    assert(x2cModel.blocks.scurr.bpi_q.sfrb1 == FOC_CURRENT_KP_SHIFT);
    assert(x2cModel.blocks.scurr.sw.bpi.b0 == FOC_SPEED_KI_TS);
    assert(x2cModel.blocks.scurr.sw.bpi.b1 == FOC_SPEED_KP);
    assert(x2cModel.blocks.scurr.sw.bpi.sfrb1 == FOC_SPEED_KP_SHIFT);
}
