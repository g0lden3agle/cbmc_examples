#include "x2c_blinky_mbd_helper.h"

#include "TableStruct.h"
#include "X2C.h"

int16_t nondet_int16(void);
int32_t nondet_int32(void);
_Bool nondet_bool(void);

volatile tTableStruct TheTableStruct;
volatile tTableStruct *TableStruct = &TheTableStruct;

/*
 * Inductively closed Q30 accumulator bounds for I_FiP16 in Blinky
 * (LIMIT_UP = +32767, LIMIT_DOWN = -32767, B0 = 164, |IN| <= 32767):
 *   max post-step i_old = ((32767 << 15) + 32767) + 164 * 32767 = +1079115611
 *   min post-step i_old = (-32767 << 15)          - 164 * 32767 = -1079082844
 */
#define MBD_OSC_I_OLD_MIN (-1079082844)
#define MBD_OSC_I_OLD_MAX (1079115611)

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
        /* Any post-init operating tick (t >= 1) */
        int32_t i_old = nondet_int32();
        __CPROVER_assume(i_old >= MBD_OSC_I_OLD_MIN && i_old <= MBD_OSC_I_OLD_MAX);

        x2cModel.blocks.sOscillator.bIntegrator.enable_old = 1u;
        x2cModel.blocks.sOscillator.bIntegrator.i_old = i_old;
        x2cModel.blocks.sOscillator.bNegation.Out = -32767;

        if (nondet_bool())
        {
            x2cModel.blocks.sOscillator.bAutoSwitch.Status = &x2cModel.blocks.sOscillator.bNegation.Out;
        }
        else
        {
            x2cModel.blocks.sOscillator.bAutoSwitch.Status = &x2cModel.blocks.sOscillator.bConstant.Out;
        }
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
