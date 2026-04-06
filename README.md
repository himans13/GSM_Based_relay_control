# GSM Based Relay Control using STM32

## Overview
This project controls a relay using GSM commands via UART communication.

## Features
- UART communication with GSM module (SIM800/SIM900)
- SMS-based relay control
- GPIO-based relay switching
- Real-time command processing

## Hardware Used
- STM32 Nucleo / STM32L4 board
- GSM Module (SIM800/SIM900)
- Relay Module

## Peripherals Used
- UART
- GPIO
- Interrupt (if used)

## Working
1. GSM module receives SMS
2. STM32 reads data via UART
3. Command is parsed
4. Relay ON/OFF accordingly

## Tools
- STM32CubeIDE
- HAL Drivers
