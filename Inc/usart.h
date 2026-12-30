#ifndef USART_H
#define USART_H

#include <stdint.h>
#include "stm32f4xx.h"     /* USART_TypeDef */

typedef struct {
	uint32_t baud;         /* ex: 115200 (uint32_t, nao uint8_t) */
} usart_config_t;

int usart_init(USART_TypeDef *usart, uint32_t fck, const usart_config_t *cfg);
int usart_tx_enable(USART_TypeDef *usart);
int usart_rx_enable(USART_TypeDef *usart);
int usart_putc(USART_TypeDef *usart, uint8_t c);
int usart_puts(USART_TypeDef *usart, const char *s);
int usart_getc(USART_TypeDef *usart, uint8_t *c);
int usart_flush(USART_TypeDef *usart);

#endif
