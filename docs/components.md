# Components List

This document lists all hardware components used in the Bluetooth Remote-Controlled Rover project.

## Bill of Materials (BOM)

| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino UNO | 1 | Main microcontroller — processes Bluetooth commands and controls motors |
| HC-05 Bluetooth Module | 1 | Wireless communication — receives commands from smartphone |
| L298N Motor Driver Module | 1 | Motor speed and direction control — drives two DC motors with PWM |
| DC Motor (Yellow) | 2 | Drive wheels — left and right motors for differential drive |
| 9V Battery | 1 | Power supply — powers L298N and Arduino |
| Jumper Wires | — | Component connections — male-to-male and male-to-female |

## Component Details

### Arduino UNO
- **Microcontroller:** ATmega328P
- **Operating Voltage:** 5V
- **Digital I/O Pins:** 14 (6 PWM outputs)
- **Role:** Receives Bluetooth serial commands via HC-05, processes them, and sends control signals to L298N motor driver

### HC-05 Bluetooth Module
- **Type:** Bluetooth 2.0 SPP (Serial Port Protocol)
- **Operating Voltage:** 3.3V - 6V
- **Communication:** UART serial (TX/RX)
- **Default Baud Rate:** 9600
- **Default PIN:** 1234 or 0000
- **Role:** Wirelessly receives commands from smartphone and transmits to Arduino via serial

### L298N Motor Driver Module
- **Type:** Dual H-Bridge motor driver
- **Drive Current:** Up to 2A per channel
- **Input Voltage:** 5V - 35V
- **Logic Voltage:** 5V
- **PWM Control:** Yes (speed control via ENA/ENB pins)
- **Role:** Amplifies Arduino control signals to drive two DC motors with variable speed and direction

### DC Motors (Yellow)
- **Type:** Standard DC geared motors
- **Voltage:** 3V - 12V (typical)
- **Role:** Provide mechanical motion for left and right wheels

### 9V Battery
- **Type:** Standard 9V alkaline battery
- **Role:** Powers the L298N motor driver, which in turn powers the Arduino via 5V output

### Jumper Wires
- **Types Used:**
  - Male-to-male: Arduino to L298N connections
  - Male-to-female: HC-05 to Arduino connections
- **Role:** Electrical connections between all components

## Notes

- **No breadboard** is used in this project — all connections are direct via jumper wires
- **No additional sensors** (IR, ultrasonic, etc.) — this is a pure remote-controlled rover
- Component selection focused on simplicity and reliability for robotics competitions
- All components are readily available and beginner-friendly

---

*Built by Dynamac Robotics Club — Embedded Systems Division*
