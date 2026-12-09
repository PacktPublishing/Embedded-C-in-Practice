# Chapter 5 — Handling Interrupts and Asynchronous Events

This chapter replaces waiting with hardware that announces events, teaches interrupt handlers to signal instead of process, and turns the firmware into an event-driven application that reacts to both a button and the PC.

## Projects

### `01-polling-button`
The starting point: the boring `main()` from Chapter 4 with the button from Chapter 3 polled inside the loop. The temperature is still reported every second, but most presses are lost while the loop sits in `delay_seconds()`.

### `02-interrupt-button`
The button moves to an interrupt, with EXTI and NVIC configured through a new `hal/exti.c`. The ISR toggles the LED directly, so a press is served as soon as the processor can take the interrupt, whatever the main loop is doing.

### `03-interrupt-button-shared-flag`
The ISR stops acting and only signals, raising a `volatile` flag that the main loop consumes. A press is no longer missed, only handled at the next pass of the loop, but presses that arrive close together merge into one.

### `03b-interrupt-button-shared-flag`
A variant of the previous project that replaces the flag with a counter, protected by a critical section, so that every press is remembered and handled.

### `04-event-driven-button-console`
The complete system: the button and a UART console produce events into a circular queue, and the main loop consumes them. A press toggles the LED, while `s` and `e` typed in the terminal start and stop the BME280 acquisition, the first event in the book to carry a payload.

## Hardware setup

All the projects use the NUCLEO-F401RE with its user button (PC13) and user LED (PA5), plus the same ambient sensor breakout as `chapter_04/03-i2c-sensor-log`:

- Any BME280 or BMP280 breakout with on-board pull-up resistors on SDA and SCL. The projects accept both (humidity is not available on a BMP280).
- Wiring: SCL to PB8 (D15), SDA to PB9 (D14), VCC to 3.3 V, GND to GND.
- I2C address: 0x76 (SDO tied to GND). Modules with SDO tied to VCC answer at 0x77; change `BME280_I2C_ADDR` in `main.c` accordingly.

The log output goes through USART2, which is wired to the ST-LINK virtual COM port. Open the board's serial port with any terminal program at 115200 baud, 8 data bits, no parity, 1 stop bit. In `04-event-driven-button-console` the same port also receives the console commands: the firmware does not echo the characters back, so enable local echo in the terminal to see what we type.

## Startup file

The vector table in `core/startup_stm32f401xx.s` lists every exception and interrupt of the STM32F401. Each handler is a weak alias of `Default_Handler`: defining a C function with the same name, such as `EXTI15_10_IRQHandler`, replaces the alias at link time, while any interrupt without a handler ends in the `Default_Handler` loop.