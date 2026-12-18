#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include "stm32f4xx.h"

#define GPIO_MODO_ENTRADA   0
#define GPIO_MODO_SAIDA     1
#define GPIO_MODO_AF        2
#define GPIO_MODO_ANALOGICO 3

typedef struct {
	uint8_t modo;
	uint8_t tipo;
	uint8_t veloc;
	uint8_t pull;
	uint8_t af;
	uint8_t nivel_ini;
} gpio_config_t;

int gpio_init(GPIO_TypeDef *porta, uint8_t pino, const gpio_config_t *cfg);
int gpio_write(GPIO_TypeDef *porta, uint8_t pino, uint8_t nivel);
int gpio_read(GPIO_TypeDef *porta, uint8_t pino);
int gpio_toggle(GPIO_TypeDef *porta, uint8_t pino);

#endif
