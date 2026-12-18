#include "gpio.h"

int main(void)
{
	gpio_config_t led = { .modo = GPIO_MODO_SAIDA };
	gpio_init(GPIOA, 5, &led);
	for (;;) {
		gpio_toggle(GPIOA, 5);
		for (volatile uint32_t i = 0; i < 500000; i++);   /* delay tosco */
	}
}
