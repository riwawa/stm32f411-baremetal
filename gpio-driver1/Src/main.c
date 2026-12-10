#include "stm32f4xx.h"
#include <stdint.h>
#include <stddef.h>
#define GPIO_MODO_ENTRADA   0 // 00 reset
#define GPIO_MODO_SAIDA     1 // 01 saida
#define GPIO_MODO_AF        2 // 10 funcao alternativa
#define GPIO_MODO_ANALOGICO 3 // 11 analogico

typedef struct {
	uint8_t modo;/* MODER:   0 entrada, 1 saída, 2 AF, 3 analógico */
	uint8_t tipo;/* OTYPER:  0 push-pull, 1 open-drain */
	uint8_t veloc;/* OSPEEDR: 0 baixa, 1 média, 2 rápida, 3 muito rápida */
	uint8_t pull;/* PUPDR:   0 nenhum, 1 pull-up, 2 pull-down */
	uint8_t af;/* AFR:     0 a 15, só usado se modo = 2 */
	uint8_t nivel_ini;/* BSRR:    0 ou 1, só usado se modo = 1 */

} gpio_config_t;

static void set_field(volatile uint32_t *reg, uint32_t pos, uint32_t mascara, uint32_t valor)
{
	*reg = (*reg & ~(mascara << pos)) | (valor << pos);
}

/*
 * porta: ponteiro pros registradores
 * pino: qual pino dentro da porta
 * cfg: ponteiro para gpio_config_t(estrutura de modo, tipo, velocidade)
 */
int validation(GPIO_TypeDef *porta, uint8_t pino) {
	if(porta==NULL || pino>15) return -1;
	if (porta != GPIOA && porta != GPIOB && porta != GPIOC &&
	    porta != GPIOD && porta != GPIOE && porta != GPIOH)
		return -1;

	return 0;
}
int gpio_init(GPIO_TypeDef *porta, uint8_t pino, const gpio_config_t *cfg) {
	if (validation(porta, pino) < 0|| cfg == NULL) return -1;
	// 1. calcular endereco da porta (bit)
	// 2. ligar o clock (liga o bit no endereco)
	uint32_t indice = ((uint32_t)porta-GPIOA_BASE) / 0x400;
	RCC->AHB1ENR |=(1u<<indice);

	// configurar o pino
	set_field(&porta->OTYPER, pino, 0x1, cfg->tipo);
	set_field(&porta->OSPEEDR, 2*pino, 0x3, cfg->veloc);
	set_field(&porta->PUPDR, 2*pino, 0x3, cfg->pull);
	if(cfg->modo==2) set_field(&porta->AFR[pino/8], 4*(pino%8), 0xF, cfg->af);
	if(cfg->modo==1) porta->BSRR= cfg->nivel_ini ? (1u << pino) : (1u << (pino + 16));
	set_field(&porta->MODER, 2*pino, 0x3, cfg->modo);

	return 0;
}

int gpio_write(GPIO_TypeDef *porta, uint8_t pino, uint8_t nivel) {
	if (validation(porta, pino) < 0) return -1;

	porta->BSRR = nivel ? (1u<<pino) : (1u<<(pino+16));
	return 0;
}

int gpio_read(GPIO_TypeDef *porta, uint8_t pino){
	if (validation(porta, pino) < 0) return -1;
	return (porta->IDR >> pino)& 1u;
}

int gpio_toggle(GPIO_TypeDef *porta, uint8_t pino) {
	if (validation(porta, pino) < 0) return -1;
	if((porta->ODR>>pino)&1u)
		porta->BSRR=(1u<<(pino+16));// ligado->desliga
	else
		porta->BSRR=(1U<<pino);// desligado->liga
	return 0;

}

int main(void)
{
	gpio_config_t led = {.modo=GPIO_MODO_SAIDA};
	gpio_init(GPIOA,5,&led);
	for(;;){
		gpio_toggle(GPIOA, 5);
		for(volatile uint32_t i = 0; i<500000;i++); // delay
	}
}

