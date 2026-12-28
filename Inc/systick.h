#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

int systick_init(uint32_t clock_hz, uint32_t tick_hz);
void delay_ms(uint32_t ms);

#endif
