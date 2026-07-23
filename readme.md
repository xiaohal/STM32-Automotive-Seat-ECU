# Automotive Seat ECU Simulation System

A STM32-based automotive seat control ECU simulation system.

This project simulates the CAN communication process between a vehicle Body Domain Controller (BDC) and a Seat Control ECU. The PC host acts as a BDC simulation node and transmits seat control commands through the CAN bus. The STM32-based Seat ECU receives these commands and performs motor control, position feedback, and fault handling.

## Main Features

- CAN-based communication simulation between BDC and Seat ECU
- Seat position control with closed-loop regulation
- Encoder feedback and PID control
- Seat zero-point calibration
- Anti-pinch protection logic
- CAN communication timeout detection and fault protection
- Real-time ECU status monitoring through OLED display

## Hardware

- Control Unit: STM32F103C8T6
- CAN Transceiver: SN65HVD230
- Motor Driver: TB6612FNG
- Actuator: JGB37-520 6V DC Encoder Motor
- CAN Adapter: CANable2
- Power Supply: 6V DC Power Supply
- Display: 0.96-inch OLED Display

## Development Environment

- Language: C
- Framework: STM32 Standard Peripheral Library
- IDE: Keil MDK
- Communication Protocol: CAN 2.0

## MCU Pin Configuration

### Motor Control Interface

| Pin | Function | Configuration |
|-----|----------|---------------|
| PA6 | TIM3_CH1 PWM Output | GPIO_Mode_AF_PP, GPIO_Speed_50MHz, TIM3 PWM Mode |
| PB10 | Motor Direction Control (AIN1) | GPIO_Mode_Out_PP, GPIO_Speed_50MHz |
| PB11 | Motor Direction Control (AIN2) | GPIO_Mode_Out_PP, GPIO_Speed_50MHz |

### Encoder Interface

| Pin | Function | Configuration |
|-----|----------|---------------|
| PA0 | Encoder Channel A Input | GPIO_Mode_IPU, GPIO_Speed_50MHz, TIM2 Encoder Mode |
| PA1 | Encoder Channel B Input | GPIO_Mode_IPU, GPIO_Speed_50MHz, TIM2 Encoder Mode |

### CAN Communication Interface

| Pin | Function | Configuration |
|-----|----------|---------------|
| PA11 | CAN RX | GPIO_Mode_IPU |
| PA12 | CAN TX | GPIO_Mode_AF_PP, GPIO_Speed_50MHz |

### OLED Display Interface

| Pin | Function | Configuration |
|-----|----------|---------------|
| PB8 | I2C SCL | GPIO_Mode_Out_OD, GPIO_Speed_50MHz |
| PB9 | I2C SDA | GPIO_Mode_Out_OD, GPIO_Speed_50MHz |

## CAN Protocol

The PC host simulates the Body Domain Controller (BDC) and sends control commands to the STM32 Seat ECU through the CAN bus.

### Seat Control Command

**CAN ID: 0x200**

| Command | Function |
|---------|----------|
| 0x01 | Position Control |
| 0x02 | Zero Calibration |
| 0x04 | Clear Fault Status |
| 0x05 | Enable Motor |
| 0x06 | Disable Motor |

### Command Examples

**1. Position Control**

```
ID: 0x200
Data: 01 0B B8 00 00 00 00 00
```

Command `0x01` controls the motor to move to the target position.  
`0x0BB8 = 3000 encoder counts`

**2. Zero Calibration**

```
ID: 0x200
Data: 02 00 00 00 00 00 00 00
```

Command `0x02` starts the zero calibration process.  
The command should be transmitted once to avoid repeated calibration triggering.

**3. Clear Fault Status**

```
ID: 0x200
Data: 04 00 00 00 00 00 00 00
```

Command `0x04` clears the ECU fault status.

**4. Enable Motor**

```
ID: 0x200
Data: 05 00 00 00 00 00 00 00
```

Command `0x05` enables motor operation.

**5. Disable Motor**

```
ID: 0x200
Data: 06 00 00 00 00 00 00 00
```

Command `0x06` disables motor operation.

## Project Highlights

This project simulates a real automotive seat ECU control workflow, including PC-based BDC command transmission, CAN communication, ECU control logic processing, actuator control, and encoder feedback, forming a complete closed-loop control system.