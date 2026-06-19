# 🤖 Bluetooth Remote-Controlled Rover

![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?logo=arduino) ![Language](https://img.shields.io/badge/Language-C%2FArduino-blue) ![Wireless](https://img.shields.io/badge/Wireless-Bluetooth%20HC--05-informational) ![Control](https://img.shields.io/badge/Control-Remote-green) ![Competition](https://img.shields.io/badge/Competition-University%20Level-orange)

> Built as part of the **Dynamac Robotics Club** — Embedded Systems division.  
> Competed in university-level robotics competitions alongside a PID line-following robot.

## 📋 Table of Contents
- [Overview](#overview)
- [How It Works](#how-it-works)
- [Components](#components)
- [Circuit Diagram](#circuit-diagram)
- [Pin Mapping](#pin-mapping)
- [Bluetooth Commands](#bluetooth-commands)
- [How to Upload & Run](#how-to-upload--run)
- [Smartphone Setup](#smartphone-setup)
- [Related Project](#related-project)
- [Competition Context](#competition-context)
- [License](#license)

## Overview

A 2-wheeled differential drive rover controlled wirelessly via Bluetooth from a smartphone. Commands are sent through an HC-05 Bluetooth module to an Arduino UNO, which drives two DC motors through an L298N motor driver with PWM speed control.

**Key Features:**
- Wireless control via Bluetooth (HC-05 module)
- Variable speed control (0-255 PWM)
- Differential steering (independent left/right motor control)
- Simple command protocol (single-character commands)
- Real-time serial feedback for debugging
- No breadboard required — direct wiring

## How It Works

The rover uses a three-tier control architecture:

1. **Smartphone App** → Sends single-character commands (F, B, L, R, S, etc.) via Bluetooth
2. **HC-05 Module** → Receives Bluetooth data and converts it to serial UART format
3. **Arduino UNO** → Reads serial commands, interprets them, and sends control signals to L298N
4. **L298N Motor Driver** → Amplifies Arduino signals and drives two DC motors with PWM speed control
5. **DC Motors** → Rotate wheels based on direction and speed commands

### Communication Flow Diagram

![Bluetooth Communication Flow](docs/bluetooth_rover_communication_flow.png)

The diagram above illustrates the complete data flow from smartphone command through Bluetooth communication to motor control.

**Control Flow:**
```
Smartphone → Bluetooth → HC-05 → Serial (D0/D1) → Arduino → Digital Pins → L298N → Motors
```

The HC-05 creates a transparent wireless serial bridge. From the Arduino's perspective, it's simply receiving serial data, whether from USB or Bluetooth.

## Components

| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino UNO | 1 | Main microcontroller |
| HC-05 Bluetooth Module | 1 | Wireless command reception |
| L298N Motor Driver | 1 | Motor speed & direction control |
| DC Motor (Yellow) | 2 | Drive wheels (left & right) |
| 9V Battery | 1 | Power supply |
| Jumper Wires | — | Component connections |

📄 See [docs/components.md](docs/components.md) for detailed component specifications.

## Circuit Diagram

![Circuit Diagram](hardware/schematic.png)

The circuit shows three main components:
- **HC-05 Bluetooth Module** (teal board, top)
- **L298N Motor Driver** (red board, bottom)
- **Two DC Motors** (yellow)

📄 See [docs/circuit-diagram.md](docs/circuit-diagram.md) for detailed wiring explanations.


## Pin Mapping

| Component Pin | Arduino Pin | Notes |
|---------------|-------------|-------|
| **HC-05 Bluetooth Module** | | |
| HC-05 VCC | 5V | Power supply (5V from Arduino) |
| HC-05 GND | GND | Ground connection |
| HC-05 TXD | D0 (RX) | Serial receive — HC-05 transmits to Arduino |
| HC-05 RXD | D1 (TX) | Serial transmit — Arduino transmits to HC-05 |
| **L298N Motor Driver** | | |
| L298N IN1 | D4 | Left motor direction control 1 |
| L298N IN2 | D5 | Left motor direction control 2 |
| L298N IN3 | D6 | Right motor direction control 1 |
| L298N IN4 | D7 | Right motor direction control 2 |
| L298N ENA | D9 | Left motor PWM speed control (PWM pin) |
| L298N ENB | D10 | Right motor PWM speed control (PWM pin) |
| L298N 12V | Battery + | 9V power input from battery |
| L298N GND | GND | Common ground (shared with Arduino) |
| L298N 5V out | Arduino VIN | Powers Arduino from L298N voltage regulator |
| **DC Motors** | | |
| Left Motor | L298N OUT1/OUT2 | Connected to L298N motor output A |
| Right Motor | L298N OUT3/OUT4 | Connected to L298N motor output B |
| **Power** | | |
| 9V Battery + | L298N 12V | Main power input |
| 9V Battery - | GND | Ground (common with all components) |

## Bluetooth Commands

The rover responds to single-character commands sent from your smartphone:

| Command | Action | Speed | Description |
|---------|--------|-------|-------------|
| `F` | Forward | Full | Both motors forward at default speed (PWM 200) |
| `B` | Backward | Full | Both motors backward at default speed (PWM 200) |
| `L` | Turn Left | Full | Left motor backward, right motor forward (spin turn) |
| `R` | Turn Right | Full | Left motor forward, right motor backward (spin turn) |
| `S` | Stop | 0 | Both motors stop immediately |
| `f` | Forward | Slow | Both motors forward at slow speed (PWM 120) |
| `b` | Backward | Slow | Both motors backward at slow speed (PWM 120) |
| `0`-`9` | Speed Adjust | Variable | Set speed level (0 = stop, 9 = max speed 255) |


### Example Command Sequences

**Accelerate Forward:**
```
5 → F → 7 → 9
```
Set speed to level 5, move forward, increase to level 7, then max speed.

**Slow Turn:**
```
2 → L
```
Set slow speed, then turn left.

**Emergency Stop:**
```
S
```
Immediate stop, regardless of current speed or direction.

📄 See [docs/bluetooth-communication.md](docs/bluetooth-communication.md) for complete command reference and communication details.

## How to Upload & Run

### ⚠️ CRITICAL: Code Upload Procedure

**You MUST disconnect HC-05 TX/RX wires from D0/D1 before uploading code!**

The Arduino uses D0/D1 for USB serial communication during code upload. If the HC-05 is connected, it interferes with the upload process and causes errors.

### Step-by-Step Upload Procedure

1. **Disconnect HC-05 wires:**
   - Remove HC-05 TXD wire from Arduino D0 (RX)
   - Remove HC-05 RXD wire from Arduino D1 (TX)

2. **Open Arduino IDE:**
   - Launch Arduino IDE
   - Open `src/bluetooth_rover/bluetooth_rover.ino`

3. **Configure Arduino IDE:**
   - Select **Board:** Tools → Board → Arduino UNO
   - Select **Port:** Tools → Port → (your Arduino's COM port)

4. **Upload code:**
   - Click the **Upload** button (→)
   - Wait for "Done uploading" message


5. **Reconnect HC-05 wires:**
   - Connect HC-05 TXD back to Arduino D0 (RX)
   - Connect HC-05 RXD back to Arduino D1 (TX)

6. **Power on:**
   - Disconnect USB cable (if using battery power)
   - Connect 9V battery to L298N
   - HC-05 LED should start blinking (pairing mode)

7. **Test via Bluetooth:**
   - Pair smartphone to HC-05 (PIN: 1234 or 0000)
   - Open a Bluetooth controller app
   - Send commands and watch the rover move!

### Optional: Serial Monitor Testing

If you want to see real-time feedback while testing:
1. Keep Arduino connected to computer via USB
2. Open Serial Monitor (Tools → Serial Monitor)
3. Set baud rate to **9600**
4. Send Bluetooth commands from smartphone
5. Serial Monitor will show received commands and actions

## Smartphone Setup

### Pairing with HC-05

1. **Enable Bluetooth** on your smartphone
2. **Search for devices** in Bluetooth settings
3. Select **"HC-05"** from the list
4. Enter PIN: **1234** or **0000** (default)
5. Wait for pairing confirmation
6. HC-05 LED will change to slow blink (connected)

### Recommended Android Apps

#### 1. **Bluetooth RC Controller** (Recommended)
- Simple button interface (Forward, Backward, Left, Right, Stop)
- Configurable button commands
- Speed control slider
- [Download from Google Play](https://play.google.com/store/apps/details?id=braulio.calle.bluetoothRCcontroller)

#### 2. **Arduino Bluetooth Controller**
- D-pad style controls
- Gamepad mode
- Voice commands (optional)
- [Download from Google Play](https://play.google.com/store/apps/details?id=com.broxcode.arduinobluetoothfree)


#### 3. **Bluetooth Serial Terminal**
- Keyboard input for manual command testing
- Real-time serial monitor
- Great for debugging
- [Download from Google Play](https://play.google.com/store/apps/details?id=de.kai_morich.serial_bluetooth_terminal)

**Note:** iOS has limited support for Bluetooth Classic (HC-05 uses SPP). Consider using an HM-10 module (Bluetooth Low Energy) for iOS compatibility.

📄 See [docs/bluetooth-communication.md](docs/bluetooth-communication.md) for detailed pairing instructions and troubleshooting.

## Related Project

🔗 **Also built:** [PID Line Following Robot](https://github.com/trabelssi/pid-line-follower-robot)

A companion project that uses IR sensors and PID control algorithm to autonomously follow black lines on white surfaces. Both projects were developed and competed together in university robotics competitions.

**Key Differences:**
- **Bluetooth Rover:** Manual remote control via smartphone
- **Line Follower:** Autonomous navigation with PID algorithm

Both projects demonstrate different aspects of robotics: wireless communication & manual control vs. sensor fusion & autonomous control.

## Competition Context

This rover was built and competed as a project of the **Dynamac Robotics Club** — Embedded Systems Division.

**Competition Type:** University-level robotics competition  
**Team:** Dynamac Robotics Club members  
**Division:** Embedded Systems  

The Bluetooth rover demonstrated wireless control and human-robot interaction, while our [PID line-following robot](https://github.com/YOUR_USERNAME/pid-line-follower-robot) showcased autonomous navigation capabilities.

### Skills Demonstrated
- Wireless communication protocols (Bluetooth SPP)
- Motor control and PWM speed regulation
- H-bridge motor driver operation
- Serial communication (UART)
- Embedded C programming
- Hardware circuit design and wiring
- Real-time command processing


## License

MIT License

Copyright (c) 2026 Dynamac Robotics Club

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

---

**Built with ❤️ by Dynamac Robotics Club — Embedded Systems Division**

For questions, suggestions, or collaboration opportunities, feel free to open an issue or reach out!
