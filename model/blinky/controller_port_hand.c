#include "controller_port.h"

#include "blinky.h"

void controller_port_init(void)
{
    blinky_init();
}

void controller_port_step(void)
{
    blinky_step();
}

int16_t controller_port_get_led(void)
{
    return g_blinky_led_out;
}

int16_t controller_port_get_osc(void)
{
    return g_blinky_osc_out;
}
