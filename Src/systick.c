#include "gpio.h"
#include "stm32f4xx.h"
#include "systick.h"
/*
 * The processor has a 24-bit system timer, SysTick, that counts down from the reload value to
 * zero, reloads (wraps to) the value in the STK_LOAD register on the next clock edge, then
 * counts down on subsequent clocks.
 * The SysTick counter reload and current value are undefined at reset, the correct
 * initialization sequence for the SysTick counter is:
 * 1. Program reload value.
 * 2. Clear current value.
 * 3. Program Control and Status register.
 *
 * 1. STK_CTRL -> ativa as funcionalidades do systick com COUNTFLAG, CLKSOURCE (origem do clock, AHB/8 ou AHB),
 * TICKINT, ENABLE (ativa o contador, qnd bit 0 tá 1, pega o STK_LOAD e decrementa, ao atingir zero
 * ativa COUNTFLAG pra 1, e depois vai pra RELOAD e comeca a contagem novamente)
 *
 */

int systick_init(uint32_t clock_hz, uint32_t tick_hz) {
	if(tick_hz==0) return -1;
	uint32_t load =  clock_hz / tick_hz - 1; //(N-1); quantos pulsos de clock cabem em um tick
	if(load<1||load>0xFFFFFF) return -1;

	SysTick->LOAD = load;
	SysTick->VAL = 0;
	SysTick->CTRL =  SysTick_CTRL_CLKSOURCE_Msk |
            		 SysTick_CTRL_TICKINT_Msk   |
					 SysTick_CTRL_ENABLE_Msk;

	return 0;
}
static volatile uint32_t ms_ticks = 0;

void SysTick_Handler(void)
{
	ms_ticks++;
}
void delay_ms(uint32_t ms)
{
	uint32_t inicio = ms_ticks;
	while ((ms_ticks - inicio) < ms);
}


