/*
 * Host (x86-64) "board model" for the X2C Blinky demo.
 *
 * Plays the role of the board: owns the TableStruct, ticks X2C_Update() at the
 * rate the model was designed for (100 us), watches the LED outport, and
 * prints every LED edge with its simulated timestamp.
 */
#include <stdint.h>
#include <stdio.h>

#include "TableStruct.h"
#include "X2C.h"

#define TICK_US 100u
#define SIM_SECONDS 5u

volatile tTableStruct TheTableStruct;
volatile tTableStruct *TableStruct = &TheTableStruct;

int main(void)
{
    initTableStruct();
    X2C_Init();

    int led_prev = -1;
    uint64_t now_us = 0;
    const uint64_t end_us = (uint64_t)SIM_SECONDS * 1000000u;
    unsigned edges = 0;

    for (; now_us < end_us; now_us += TICK_US)
    {
        X2C_Update();
        const int led = (*x2cModel.outports.bLED > 0) ? 1 : 0;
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
