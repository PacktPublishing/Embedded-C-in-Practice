# Chapter 4 — Designing Reusable Peripheral Drivers

This chapter turns register-level code into reusable drivers, fills the `hal/` folder for real, and leaves the microcontroller for the first time to talk to an external chip over I2C.

## Projects

### `01-hal-gpio`
The GPIO abstraction on its own: one function to configure a pin, one to drive it, one to read it. The LED follows the user button, both handled directly through the HAL, no driver in between.

### `02-hal-uart`
The UART driver with a hardware-independent instance and an internally managed handle. `main()` writes to `UART_2` directly, same pattern as the GPIO project.

### `03-i2c-sensor-log`
The complete system: a BME280 read over I2C, reported through the log module over UART, with the LED as an error indicator. Every layer from this chapter working together.

## Hardware setup

`01-hal-gpio` and `02-hal-uart` only need the NUCLEO-F401RE. `03-i2c-sensor-log` also needs an ambient sensor breakout:

- Any BME280 or BMP280 breakout with on-board pull-up resistors on SDA and SCL. Many low-cost "BME280" modules are actually BMP280s; the project accepts both (humidity is not available on a BMP280).
- Wiring: SCL to PB8 (D15), SDA to PB9 (D14), VCC to 3.3 V, GND to GND.
- I2C address: 0x76 (SDO tied to GND). Modules with SDO tied to VCC answer at 0x77; change `BME280_I2C_ADDR` in `main.c` accordingly.

The log output of `02-hal-uart` and `03-i2c-sensor-log` goes through USART2, which is wired to the ST-LINK virtual COM port. Open the board's serial port with any terminal program at 115200 baud, 8 data bits, no parity, 1 stop bit.
