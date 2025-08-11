# OBD-II Simulator for STM32F4

![STM32 CAN Bus](https://img.shields.io/badge/Protocol-CAN%202.0B-brightgreen)
![STM32](https://img.shields.io/badge/Platform-STM32F427-blue)
![License](https://img.shields.io/badge/License-MIT-orange)

An OBD-II simulator implementation for STM32F4 microcontrollers using CAN1 interface, compatible with standard OBD-II scanners and diagnostic tools.

## Features

- 🚗 Simulates standard OBD-II PID responses
- 📡 CAN 2.0B communication at configurable baud rates (125k, 250k, 500k, 1M)
- 🔧 Supports multiple OBD-II services:
  - Mode 01 (Current data)
  - Mode 03 (Diagnostic trouble codes)
  - Mode 09 (Vehicle information)
- 📊 Simulates dynamic vehicle parameters:
  - Engine RPM
  - Vehicle speed
  - Coolant temperature
  - Throttle position
  - Fuel system status
- 🔌 UART interface for monitoring and control
- ⚡ Interrupt-driven architecture for efficient operation

## Hardware Requirements

- STM32F427 microcontroller
- CAN transceiver (e.g., TJA1050)
- OBD-II connector or compatible CAN interface
- USB-to-UART converter for monitoring (optional)

## Pin Configuration

| STM32 Pin | Function      | Connection          |
|-----------|---------------|---------------------|
| PD0       | CAN1_RX       | CAN transceiver RX  |
| PD1       | CAN1_TX       | CAN transceiver TX  |
| USART1_TX | Debug output  | USB-UART converter  |
| USART1_RX | Command input | USB-UART converter  |

## Software Setup

1. **Development Environment**:
   - STM32CubeIDE
   - STM32CubeMX (for peripheral configuration)
   - Terminal program (PuTTY, Tera Term, etc.)

2. **Dependencies**:
   - STM32F4 HAL Library
   - Standard Peripheral Library (if not using HAL)

## Installation

1. Clone the repository:
   ```bash
   git clone https://github.com/AHMAD-KANJO/OBD2_Simulator.git
   ```

2. Import project into STM32CubeIDE

3. Configure project settings:
   - Set correct MCU variant (STM32F427xx)
   - Configure clock settings for your board
   - Adjust CAN baud rate if needed

4. Build and flash to target device