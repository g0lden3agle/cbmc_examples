/*
 * Host (x86-64) "board model" for the Blinky demo (IMPL=mbd or IMPL=hand).
 *
 * Plays the role of the board: ticks controller_port_step() at the rate the
 * model was designed for (100 us), watches the LED outport, and prints every
 * LED edge with its simulated timestamp.
 */
#include <stdint.h>
#include <stdio.h>

#include "controller_port.h"

#define TICK_US 100u
#define SIM_SECONDS 5u

int main(void)
{
    controller_port_init();

    int led_prev = -1;
    uint64_t now_us = 0;
    const uint64_t end_us = (uint64_t)SIM_SECONDS * 1000000u;
    unsigned edges = 0;

    for (; now_us < end_us; now_us += TICK_US)
    {
        controller_port_step();
        const int led = (controller_port_get_led() > 0) ? 1 : 0;
        if (led != led_prev)
        {
            printf("%10llu us  LED=%d\n", (unsigned long long)now_us, led);
            led_prev = led;
            edges++;
        }
    }
    printf("edges=%u over %u s\n", edges, SIM_SECONDS);
    return 0;
}
