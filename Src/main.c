#include "gpio.h"
#include "systick.h"
#include "usart.h"

#define CLOCK_HZ 16000000u   /* HSI, clock do reset */

static void usart_puts(USART_TypeDef *u, const char *s)
{
	while (*s)
		usart_putc(u, (uint8_t)*s++);
}

int main(void)
{
	/* LED LD2 = PA5, saída */
	gpio_config_t led = { .modo = GPIO_MODO_SAIDA };

	/* USART2: PA2 = TX, PA3 = RX, ambos AF7 */
	gpio_config_t pino_af = { .modo = GPIO_MODO_AF, .af = 7 };

	usart_config_t ucfg = { .baud = 115200 };

	if (systick_init(CLOCK_HZ, 1000) < 0) for (;;);

	gpio_init(GPIOA, 5, &led);
	gpio_init(GPIOA, 2, &pino_af);
	gpio_init(GPIOA, 3, &pino_af);

	if (usart_init(USART2, CLOCK_HZ, &ucfg) < 0) for (;;);
	usart_tx_enable(USART2);

	for (;;) {
		gpio_toggle(GPIOA, 5);
		usart_puts(USART2, "oi\r\n");
		delay_ms(500);
	}
}
