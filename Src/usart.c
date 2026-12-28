#include "gpio.h"
#include "stm32f4xx.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
	uint32_t baud;
}usart_config_t;

static int usart_validation(USART_TypeDef *usart)
{
	if (usart != USART1 && usart != USART2 && usart != USART6)
		return -1;
	return 0;
}
int usart_init(USART_TypeDef *usart, uint32_t fck, const usart_config_t *cfg) {
	if (usart_validation(usart) < 0 || cfg == NULL) return -1;
	if (cfg->baud == 0 || fck == 0) return -1;

	uint32_t brr = (fck + cfg->baud / 2) / cfg->baud;
	if (brr < 16 || brr > 0xFFFF) return -1;   /* USARTDIV >= 1 e cabe em 16 bits */

	// clock
	if(usart==USART1)	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
	else if(usart==USART2) RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
	else if(usart==USART6) RCC->APB2ENR |= RCC_APB2ENR_USART6EN;

	// config
	usart->BRR = brr;
	usart->CR1 =USART_CR1_UE;

	return 0;
}
/*
 * TX: liga o TE (CR1 bit 3). O transmissor passa a mandar os bits do
 *     registrador de deslocamento pela saida da USART (pino TX, que ja
 *     foi ligado a ela via gpio_init com AF7). Agora da pra mandar bytes.
 *
 * RX: liga o RE (CR1 bit 2). O receptor passa a observar o pino RX
 *     (ligado a USART via gpio_init) procurando um start bit. Agora da
 *     pra receber bytes.
 */
int usart_tx_enable(USART_TypeDef *usart){
	if(usart_validation(usart) <0) return -1;
	usart->CR1 |= USART_CR1_TE;
	return 0;
}
int usart_rx_enable(){
	if(usart_validation(usart) <0) return -1;
	usart->CR1 |= USART_CR1_RE;
	return 0;
}
/*
 * entregar 1 byte ao transmissor sem perder nenhum.
 *
 */

int usart_putc(USART_TypeDef *usart, uint8_t c){
	if(usart_validation(usart) <0) return -1;
	while (!(usart->SR & USART_SR_TXE)) {}

	usart->DR =c;
	return 0;

}
/*
 * Espera o TC (SR bit 6) ficar em 1.
 *  serve pra garantir que o ultimo byte saiu inteiro pela linha
 */
int usart_flush (USART_TypeDef *usart){
	if(usart_validation(usart) <0) return -1;
	while (!(usart->SR & USART_SR_TC)) {}

	return 0;
}
/*
 * receber 1 byte ao transmissor sem perder nenhum.
 *
 */
int usart_getc(USART_TypeDef *usart, uint8_t *c) {
	if (usart_validation(usart) < 0 || c == NULL) return -1;

	while (!(usart->SR & USART_SR_RXNE)){}

	uint32_t sr = usart->SR;          /* guarda p/ checar erros */
	*c = usart->DR;                   /* le o byte (limpa o RXNE) */

	if (sr & (USART_SR_ORE | USART_SR_FE | USART_SR_NE | USART_SR_PE)) return -1;
	return 0;
}

int usart_puts(USART_TypeDef *u, const char *s)
{
	if (usart_validation(usart) < 0 || s == NULL) return -1;

	while(*s) {
		if(usart_putc(usart, (uint8_t)*s++) <0) return -1;
	}
	return 0;
}
