/*
 * AVR "board" for the X2C Blinky demo, run in simavr (default ATmega328P = Arduino Uno).
 *
 *   PB5 (Arduino D13, the on-board LED) = model outport bLED
 *   PB4                                 = high while X2C_Update() runs
 *                                         (shows CPU load / overruns in VCD)
 *
 * Timer1 CTC fires every TICK_US (default 200 us; 100 us does not fit, see README) @ 16 MHz and runs the X2C step.
 */
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/sleep.h>
#include <stdint.h>

#include "TableStruct.h"
#include "X2C.h"

#include <simavr/avr/avr_mcu_section.h>
AVR_MCU(16000000UL, MCU_NAME);
AVR_MCU_VCD_FILE("blinky_avr.vcd", 1000);
AVR_MCU_VCD_PORT_PIN('B', 5, "LED");
AVR_MCU_VCD_PORT_PIN('B', 4, "BUSY");

#ifndef TICK_US
#define TICK_US 200UL
#endif
#define OCR_TICK ((F_CPU / 1000000UL) * TICK_US - 1UL)

volatile tTableStruct TheTableStruct;
volatile tTableStruct *TableStruct = &TheTableStruct;

ISR(TIMER1_COMPA_vect)
{
    PORTB |= _BV(4);
    X2C_Update();
    if (*x2cModel.outports.bLED > 0)
    {
        PORTB |= _BV(5);
    }
    else
    {
        PORTB &= (uint8_t)~_BV(5);
    }
    PORTB &= (uint8_t)~_BV(4);
}

int main(void)
{
    DDRB |= _BV(5) | _BV(4);

    initTableStruct();
    X2C_Init();

    TCCR1A = 0;
    TCCR1B = _BV(WGM12) | _BV(CS10); /* CTC, no prescaler */
    OCR1A = (uint16_t)OCR_TICK;
    TIMSK1 = _BV(OCIE1A);
    sei();

    for (;;)
    {
        set_sleep_mode(SLEEP_MODE_IDLE);
        sleep_mode();
    }
}
