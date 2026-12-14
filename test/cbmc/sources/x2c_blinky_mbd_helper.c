#include "x2c_blinky_mbd_helper.h"

#include "TableStruct.h"
#include "X2C.h"

int16_t nondet_int16(void);
int32_t nondet_int32(void);
_Bool nondet_bool(void);

volatile tTableStruct TheTableStruct;
volatile tTableStruct *TableStruct = &TheTableStruct;

/*
 * Tight inductively closed Q30 accumulator envelope for sOscillator in Blinky:
 *   TH   = 16384 << 15   = 536870912
 *   STEP = 164 * 32767   =   5373788
 * Because hysteresis flips at +-TH with a 1-tick LoopBreaker delay, i_old
 * never exceeds +-(TH + 2*STEP) = +-547618488 (well inside +-32767 Q15).
 */
#define MBD_OSC_TH (536870912)
#define MBD_OSC_STEP (5373788)
#define MBD_OSC_BOUND_NEAR (MBD_OSC_TH + MBD_OSC_STEP)
#define MBD_OSC_BOUND_FAR (MBD_OSC_TH + (2 * MBD_OSC_STEP))

void mbd_blinky_init(void)
{
    initTableStruct();
    X2C_Init();
}

void mbd_blinky_step(void)
{
    X2C_Update();
}

int16_t mbd_blinky_get_led(void)
{
    return *x2cModel.outports.bLED;
}

int16_t mbd_blinky_get_osc(void)
{
    return *x2cModel.outports.bOsc_out;
}

void mbd_blinky_set_nondet_led_state(void)
{
    mbd_blinky_init();

    x2cModel.blocks.bSinGen.phi = nondet_int16();
    if (nondet_bool())
    {
        x2cModel.blocks.bAutoSwitch.Status = &x2cModel.blocks.bLED_off.Out;
    }
    else
    {
        x2cModel.blocks.bAutoSwitch.Status = &x2cModel.blocks.bLED_on.Out;
    }
    x2cModel.blocks.bAutoSwitch.Out = *x2cModel.blocks.bAutoSwitch.Status;
}

void mbd_blinky_set_nondet_all_states(void)
{
    mbd_blinky_set_nondet_led_state();

    if (nondet_bool())
    {
        /* Pre-first-tick state (immediately after X2C_Init) */
        x2cModel.blocks.sOscillator.bIntegrator.enable_old = 0u;
        x2cModel.blocks.sOscillator.bIntegrator.i_old = ((int32)16384) << 15;
        x2cModel.blocks.sOscillator.bNegation.Out = 0;
        x2cModel.blocks.sOscillator.bAutoSwitch.Status = &x2cModel.blocks.sOscillator.bConstant.Out;
        x2cModel.blocks.sOscillator.bAutoSwitch.Out = 0;
        x2cModel.blocks.sOscillator.bLoopBreaker.Out = 0;
    }
    else
    {
        /* Any post-init operating tick (t >= 1) within the reachable oscillator envelope */
        int32_t i_old = nondet_int32();
        bool hyst_neg = nondet_bool();

        if (hyst_neg)
        {
            __CPROVER_assume(i_old >= -MBD_OSC_BOUND_NEAR && i_old <= MBD_OSC_BOUND_FAR);
            x2cModel.blocks.sOscillator.bAutoSwitch.Status = &x2cModel.blocks.sOscillator.bNegation.Out;
        }
        else
        {
            __CPROVER_assume(i_old >= -MBD_OSC_BOUND_FAR && i_old <= MBD_OSC_BOUND_NEAR);
            x2cModel.blocks.sOscillator.bAutoSwitch.Status = &x2cModel.blocks.sOscillator.bConstant.Out;
        }

        x2cModel.blocks.sOscillator.bIntegrator.enable_old = 1u;
        x2cModel.blocks.sOscillator.bIntegrator.i_old = i_old;
        x2cModel.blocks.sOscillator.bNegation.Out = -32767;
        x2cModel.blocks.sOscillator.bAutoSwitch.Out = *x2cModel.blocks.sOscillator.bAutoSwitch.Status;
    }
}

int16_t mbd_state_led_phi(void)
{
    return x2cModel.blocks.bSinGen.phi;
}

bool mbd_state_osc_enable_old(void)
{
    return x2cModel.blocks.sOscillator.bIntegrator.enable_old != 0u;
}

int32_t mbd_state_osc_i_old(void)
{
    return x2cModel.blocks.sOscillator.bIntegrator.i_old;
}

int16_t mbd_state_osc_pending_out(void)
{
    return x2cModel.blocks.sOscillator.bAutoSwitch.Out;
}

bool mbd_state_osc_hyst_is_neg(void)
{
    return x2cModel.blocks.sOscillator.bAutoSwitch.Status == &x2cModel.blocks.sOscillator.bNegation.Out;
}
