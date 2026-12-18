# stm32f411-baremetal

Bare-metal drivers for the STM32F411RE (Nucleo-64), written from scratch.
No HAL, no code generators. Everything is built from the datasheet and the
reference manual, using only the CMSIS register definitions.

The goal is to learn how each peripheral really works, so every driver follows
the same pattern: enable the clock, configure, use.

## Drivers

| Driver  | Status      | Notes                                      |
|---------|-------------|--------------------------------------------|
| GPIO    | done        | init, write, read, toggle                  |
| SysTick | done        | 1 ms tick, blocking `delay_ms`             |
| USART2  | in progress | init, TX, RX (PA2/PA3, AF7)                |
| EXTI    | planned     |                                            |
| Timers  | planned     |                                            |
| ADC     | planned     |                                            |
| DMA     | planned     |                                            |
| SPI     | planned     |                                            |
| I2C     | planned     |                                            |

## Hardware

- Board: NUCLEO-F411RE (STM32F411RET6, Cortex-M4)
- LED LD2: PA5
- User button B1: PC13
- Virtual COM port (ST-LINK): USART2 on PA2 (TX) / PA3 (RX)

## Project layout

```
Inc/      driver headers (gpio.h, systick.h, usart.h)
Src/      driver sources and main.c
Startup/  startup file
*.ld      linker scripts
```

## Example

Blink the LED and print over the serial port:

```c
gpio_config_t led = { .modo = GPIO_MODO_SAIDA };
gpio_init(GPIOA, 5, &led);
systick_init(16000000, 1000);   /* 1 ms tick, 16 MHz HSI */

for (;;) {
    gpio_toggle(GPIOA, 5);
    delay_ms(500);
}
```

## Build and flash

1. Open the project in STM32CubeIDE and build it.
2. Flash with Run/Debug (ST-LINK), or copy the generated `.bin`
   to the `NODE_F411RE` drive that appears when the board is plugged in.
3. For USART tests, open a serial terminal at 115200 8N1 on the ST-LINK port.

## Documents used

- RM0383: STM32F411 reference manual (registers)
- STM32F411xC/E datasheet (pinout, alternate functions)
- PM0214: STM32 Cortex-M4 programming manual (NVIC, SysTick)
- UM1724: Nucleo-64 board user manual (board pins)
