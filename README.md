# Embedded C in Practice

**Writing Maintainable Firmware for Real Embedded Systems**

This is the code repository for [Embedded C in Practice](), published by Packt.

## What is this book about?

Master Embedded C for microcontroller-based systems. Learn to build maintainable and professional firmware through practical, real-world embedded system design, from hardware interaction to production-ready architectures.

This book takes a hands-on, system-level approach to Embedded C firmware development, focusing on how to design maintainable firmware for real microcontroller-based systems.

The book covers the complete journey from understanding how C code executes on a microcontroller and interacts with hardware, to designing modular drivers and production-oriented firmware architectures.

Key topics include:

* Understand how Embedded C code executes on microcontrollers
* Design maintainable firmware projects
* Apply Embedded C language features effectively
* Implement hardware control through registers and peripherals
* Design reusable and modular drivers
* Develop interrupt-driven and timer-based firmware
* Debug, test and validate firmware on real hardware
* Build reliable and production-ready embedded systems

## Instructions and Navigations

All of the code is organized into folders by chapter.

Each chapter can contain one or more independent projects. Projects are designed to be built from the command line and, where applicable, flashed directly to the target hardware.

For example:

```text
Embedded-C-In-Practice/
├── README.md
├── REQUIREMENTS.md
│
├── chapter_03/
│   ├── README.md
│   ├── 01-led/
│   └── ...
├── chapter_04/
├── chapter_05/
└── ...
```

Each project contains the source code and build files required to reproduce the examples.

## Software and Hardware Requirements

The development environment and dependencies used throughout the book are documented in [`REQUIREMENTS.md`](REQUIREMENTS.md).

The projects use a minimal bare-metal development environment and intentionally avoid vendor HALs when direct hardware access better supports the concepts covered in the book.

## Building and Running a Project

Every project builds and flashes in the same way. From the project folder, for example `chapter_04/03-i2c-sensor-log`:

```bash
make          # build the firmware into the build/ folder
make flash    # program the board through the on-board ST-LINK
make clean    # remove the build/ folder
```

`make flash` uses `STM32_Programmer_CLI` over SWD, so the board must be connected through its USB port and STM32CubeProgrammer must be installed (see [`REQUIREMENTS.md`](REQUIREMENTS.md)). The board resets and starts running the new firmware as soon as programming completes.

Projects that print messages send them through USART2, which the NUCLEO-F401RE connects to the ST-LINK virtual COM port. Open that port with any serial terminal at 115200 baud, 8 data bits, no parity, 1 stop bit. The port usually appears as `/dev/ttyACM0` on Linux, `/dev/tty.usbmodem*` on macOS, and a `COM` port on Windows.

Any additional hardware a project needs, such as a sensor and its wiring, is described in the README of its chapter.

## Repository Structure

Each chapter contains the projects introduced in that part of the book.

Projects are initially kept self-contained so that they can be built and understood independently. As the book progresses, the firmware architecture evolves together with the concepts introduced in each chapter.

See the README inside each chapter for a brief description of its projects.

## Errata

Errata and corrections will be documented here as they become available.

## Related Resources

The book is available on [Amazon]().

## About the Author

**Leonardo Cavagnis** is a Firmware Engineer with over 10 years of experience in embedded systems development. He currently works at Arduino, contributing to the design and development of embedded hardware and software platforms that make electronics and edge AI more accessible.

His expertise spans Embedded C programming, microcontroller architecture, and real-world firmware design across industrial, automotive, and consumer applications.

Alongside his engineering work, he is involved in Developer Relations and contributes to technical communities and educational initiatives focused on sharing practical knowledge in embedded systems.

## License

This repository is licensed under the [MIT License](LICENSE).

Copyright (c) 2026 Packt.
