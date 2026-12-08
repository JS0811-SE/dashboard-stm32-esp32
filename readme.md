# STM32H747I-DISCO Electric Vehicle Dashboard

An embedded dashboard project built for the STM32H747I-DISCO board. It combines a TouchGFX graphical interface with FreeRTOS and an ESP32 serial data link.

## Features

- TouchGFX dashboard running on the Cortex-M7.
- Dual-core STM32H747 project structure (CM7 and CM4).
- UART8 reception from an ESP32 at 115200 baud, 8-N-1.
- Incoming UART frame format: `0xA0`, speed, battery level, time (one byte per value).
- LCD and graphics support using the STM32 display peripherals, SDRAM, and DMA2D.
- Dashboard controls for LEDs and the motor/vehicle on-off function.

The current ESP32 communication code receives data only. The interface contains additional display fields that may require further sensor integration.

## Hardware and software

- STM32H747I-DISCO development board.
- ESP32 connected to the STM32 UART8 pins (check the board wiring and pin configuration before connecting).
- STM32CubeIDE and STM32CubeMX.
- TouchGFX Designer 4.25 or a compatible version.
- STM32CubeProgrammer for flashing the board.

## Build and flash

1. Install the STM32 and TouchGFX tools listed above.
2. Open the STM32CubeIDE CM7 and CM4 projects from `STM32CubeIDE/`.
3. Build both cores using the supplied project configuration.
4. Flash the resulting firmware to the STM32H747I-DISCO with STM32CubeProgrammer.

Tool versions and project settings may need adjustment to match your local STM32CubeIDE and TouchGFX installations.

## Licensing

This repository includes vendor and third-party components. Their respective licenses and redistribution terms apply; review the license files in the relevant component directories before redistributing this repository or its contents.
git --versiongit --version