#ifndef CONTROLLER_PORT_H
#define CONTROLLER_PORT_H

#include <stdint.h>

void controller_port_init(void);
void controller_port_step(void);
int16_t controller_port_get_led(void);
int16_t controller_port_get_osc(void);

#endif /* CONTROLLER_PORT_H */
