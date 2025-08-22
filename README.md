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

## Usage

### Basic Operation

1. Connect CAN interface to OBD-II port or CAN analyzer
2. Power up the STM32 board
3. The simulator will automatically respond to OBD-II requests

### UART Commands

Connect to the UART interface (default 115200 baud) to send commands:

| Command | Description                     |
|---------|---------------------------------|
| `s`     | Show current simulator status   |
| `r`     | Reset all simulated values      |
| `d`     | Toggle dynamic simulation      |
| `v`     | Print CAN bus configuration    |
| `h`     | Show help menu                 |

### Supported OBD-II PIDs

The simulator currently supports these Mode 01 PIDs:

- 0x04 - Calculated engine load
- 0x05 - Engine coolant temperature
- 0x0C - Engine RPM
- 0x0D - Vehicle speed
- 0x11 - Throttle position
- 0x1F - Run time since engine start
- 0x2F - Fuel level input
- 0x46 - Ambient air temperature

## Configuration

Modify `obd2.h` to adjust:

```c
// CAN Bus Settings
#define CAN_PRESCALER     4
#define CAN_BS1          CAN_BS1_8TQ
#define CAN_BS2          CAN_BS2_7TQ

// Simulation Parameters
#define SIM_ENGINE_IDLE_RPM     800
#define SIM_ENGINE_MAX_RPM      6000
#define SIM_MAX_SPEED_KPH       180
```

## Example Output

```
OBD-II Simulator Ready
CAN Bus: 500 kbps
Engine: IDLE
Supported PIDs: 01-20, 21-40, 41-60

> Received OBD request: 7DF [02 01 0C 00 00 00 00 00]
> Responding with: 7E8 [04 41 0C 0B B8]
```

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Contributing

Contributions are welcome! Please open an issue or pull request for any improvements.

## Acknowledgments

- STMicroelectronics for STM32Cube libraries
- SAE International for OBD-II standards
- CAN in Automation (CiA) for CAN specifications