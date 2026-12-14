#include "controller_port.h"

#include "TableStruct.h"
#include "X2C.h"

volatile tTableStruct TheTableStruct;
volatile tTableStruct *TableStruct = &TheTableStruct;

void controller_port_init(void)
{
    initTableStruct();
    X2C_Init();
}

void controller_port_step(void)
{
    X2C_Update();
}

int16_t controller_port_get_led(void)
{
    return *x2cModel.outports.bLED;
}

int16_t controller_port_get_osc(void)
{
    return *x2cModel.outports.bOsc_out;
}
