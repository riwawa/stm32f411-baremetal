#ifndef ADC_H
#define ADC_H
#include <stdint.h>
#include "stm32f4xx.h"     /* ADC_TypeDef */

int adc_init(ADC_TypeDef *adc);  /* Requer systick_init() chamado antes (usa delay_ms para esperar o tSTAB).*/
int adc_read(ADC_TypeDef *adc, uint8_t canal, uint16_t *valor);

#endif
