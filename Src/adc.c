#include "stm32f4xx.h"
#include <stddef.h>
#include <stdint.h>
#include "adc.h"
#include "systick.h"

/*
 * Liga o clock do ADC (RCC_APB2ENR) e o proprio ADC (ADON).
 * Nao configura o pino: o pino analogico e feito no main com gpio_init.
 */
int adc_init(ADC_TypeDef *adc){
	if (adc != ADC1) return -1;

	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN; // clock da interface
	adc->CR2 |= ADC_CR2_ADON;  			// ligar ADC
	delay_ms(2);                            /* tSTAB (3 us max); 2 ms garante */

	return 0;
}

/*
 * Faz 1 conversao do canal pedido e devolve o resultado (0..4095) em *valor.
 * Bloqueia ate o fim da conversao (flag EOC).
 * Retorna 0 em sucesso, -1 se adc, canal ou valor forem invalidos.
 */
int adc_read(ADC_TypeDef *adc, uint8_t canal, uint16_t *valor){
	if(adc!=ADC1 ||canal>15||valor==NULL) return -1;

	adc->SQR1 &= ~ADC_SQR1_L;
	adc->SQR3 &= ~ADC_SQR3_SQ1;
	adc->SQR3 |= canal;

	adc->CR2 |= ADC_CR2_SWSTART;
	while (!(adc->SR & ADC_SR_EOC)) { }

	*valor = adc->DR;
	return 0;
}
