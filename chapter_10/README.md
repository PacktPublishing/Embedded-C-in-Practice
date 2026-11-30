# Chapter 10 — Engineering Reliable and Fault-Tolerant Systems

This chapter gives the firmware the means to cope with trouble while nobody is watching. The five projects start from the complete system of Chapter 9 and add, one at a time, a watchdog that resets a firmware that has stopped, a record of why each reset happened, an error path from the drivers to the application, a handler for processor faults, and the defensive checks that keep problems from turning into failures. Each project is complete and runs on its own, and each one starts from the previous.

## Projects

### `01-watchdog`

The complete system from Chapter 9 with the independent watchdog. `hal/iwdg.c` configures it with a prescaler of 32, so that one count lasts one millisecond at the nominal LSI frequency, and freezes it while a debugger holds the processor halted. `drivers/watchdog.c` holds the timeout, 500 ms, and provides `watchdog_feed()`. The watchdog starts right after the log module and is fed once per pass of the main loop, next to `update_led()`, never from an interrupt handler. Type `w` to stop the main loop with interrupts still enabled: the watchdog resets the board after one timeout. Two side effects are left on purpose and fixed later: the blink code of the stack guard (`x`) is cut short by the watchdog, and a sensor missing at startup turns into a reset every half second.

### `02-reset-cause`

Adds `hal/reset.c`, which reads the reset flags in `RCC_CSR` once at startup and clears them, `hal/backup.c`, which gives access to the 20 RTC backup registers, and `drivers/recovery.c`, which keeps two values in them: the number of unexpected resets in a row and whether the system was monitoring. Every boot logs its cause. After a watchdog reset, a system that was monitoring resumes monitoring. After three failures in a row it stays in IDLE with an error in the log. A software timer clears the count after 60 s of normal operation. No change to the linker script.

### `03-error-reporting`

`read_temperature()` reports failures: a warning at the first one, `sensor: lost` at the third in a row, and `sensor: back` when readings resume. While the sensor is lost, `dispatch_limits()` sends `INPUT_OVER_THRESHOLD`, so the state machine of Chapter 7, unchanged, goes to ALERT and runs the fan. The callbacks publish through `publish()`, which counts the events that find the queue full, and the main loop logs the count when it grows. A sensor missing at startup no longer stops the firmware: the system starts as if the sensor had just been lost.

### `04-fault-handler`

The startup file names `HardFault_Handler` in the vector table and defines it as a weak alias of `Default_Handler` (`.weak` and `.thumb_set`). `drivers/fault.c` defines the handler and `fault_stop()`, the single path for failures the firmware cannot continue from. Nothing on that path relies on RAM, which the failure may have corrupted: it saves the cause, `CFSR`, `HFSR`, and the fault address in backup registers first, calls `fault_safe_state()`, a weak function that `main.c` overrides to turn the fan off through `fan_force_off()` (the fan pin becomes a plain GPIO output driven low, without touching the state of the PWM driver), shows the blink code of the cause twice through `blink_code_signal()`, which feeds the watchdog while it waits, and resets with `NVIC_SystemReset()`. A second fault while the path runs finds the record already saved and resets at once. The stack guard uses the same path. After the reset, the record is logged, after a software reset and also after a watchdog reset. Type `f` to call an invalid address and see a processor fault reported.

### `05-defensive-checks`

The final state of the chapter. The I2C HAL bounds every wait in time with the DWT cycle counter (1 ms per wait), closes every failed transfer with a stop condition and clears the acknowledge failure, arbitration lost, and bus error flags, and gains `i2c_recover()`, which clocks SCL by hand to release a stuck SDA line, resets the peripheral with `SWRST`, and configures it again. `bme280_recover()` builds on it, and the application tries it after every failed reading once the sensor is lost. Readings outside the operating range of the sensor are rejected and counted as failures: type `v` to make the next reading return 213 degrees. `drivers/fault.h` adds an `ASSERT()` macro, and the state machine asserts that its state is valid at every dispatch.
