# Circuit Diagram & Pin Mapping

This document provides the complete wiring diagram and pin connections for the Bluetooth Remote-Controlled Rover.

## Circuit Schematic

![Circuit Diagram](../hardware/schematic.png)

The circuit consists of three main components connected to the Arduino UNO:
1. **HC-05 Bluetooth Module** (teal board, top) — Wireless command reception
2. **L298N Motor Driver** (red board, bottom) — Motor control and power distribution
3. **Two DC Motors** (yellow) — Left and right drive motors

## Complete Pin Mapping Table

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

## Pin Functions Explained

### HC-05 Bluetooth Module Pins

- **VCC (5V):** Powers the HC-05 module. The module can operate from 3.3V to 6V, so 5V from Arduino is safe.
- **GND:** Ground reference shared with Arduino.
- **TXD → D0 (RX):** HC-05's transmit pin connects to Arduino's receive pin. This is where the Arduino receives Bluetooth commands.
- **RXD → D1 (TX):** HC-05's receive pin connects to Arduino's transmit pin. Used for sending acknowledgments or debugging data back to the smartphone.

### L298N Motor Driver Pins

- **IN1, IN2:** Control the direction of the left motor (Motor A). Different combinations of HIGH/LOW make the motor spin forward, backward, or brake.
- **IN3, IN4:** Control the direction of the right motor (Motor B).
- **ENA (Enable A):** PWM pin that controls the speed of the left motor. PWM value 0 = stopped, 255 = full speed.
- **ENB (Enable B):** PWM pin that controls the speed of the right motor.
- **12V:** Power input from the 9V battery (despite the label "12V", it accepts 5V-35V).
- **GND:** Common ground shared across all components.
- **5V out:** The L298N has an onboard voltage regulator that outputs 5V. This is used to power the Arduino UNO via its VIN pin.

### Motor Connections

- **OUT1/OUT2:** Terminals for the left motor (Motor A). Polarity determines direction.
- **OUT3/OUT4:** Terminals for the right motor (Motor B). Polarity determines direction.

## How Bluetooth Serial Communication Works

The HC-05 Bluetooth module creates a wireless serial bridge between the Arduino and a smartphone. Here's how it works:

1. **Pairing:** The smartphone pairs with the HC-05 module (default PIN: 1234 or 0000). The HC-05 appears as a Bluetooth device named "HC-05" or similar.

2. **Serial Protocol:** Once paired, the HC-05 uses Serial Port Profile (SPP) to create a virtual serial connection. Any data sent from the smartphone is transmitted wirelessly to the HC-05.

3. **UART Communication:** The HC-05 converts Bluetooth data to UART (serial) format and sends it to the Arduino via the TXD pin (connected to Arduino RX/D0).

4. **Arduino Processing:** The Arduino reads incoming serial data using `Serial.read()`, interprets the command (e.g., 'F' for forward), and executes the corresponding motor control logic.

5. **Bidirectional:** The Arduino can also send data back to the smartphone via `Serial.print()`, which goes through TX/D1 to HC-05 RXD, and then wirelessly back to the smartphone.

## Power Flow

```
9V Battery → L298N 12V input
            ↓
L298N 5V regulator → Arduino VIN (powers Arduino)
                   → HC-05 VCC (via Arduino 5V pin)
                   ↓
            L298N drives motors at battery voltage
```

The L298N acts as both a motor driver and a power distribution hub. It steps down the 9V battery to 5V for the Arduino and HC-05, while using the full battery voltage to drive the motors.

## ⚠️ Important: Code Upload Warning

**You MUST disconnect the HC-05 TX and RX wires from Arduino pins D0 and D1 before uploading code!**

**Why?** The Arduino uses D0/D1 for USB serial communication during code upload. If the HC-05 is connected, it interferes with the upload process and causes errors.

**Procedure:**
1. Disconnect HC-05 TXD from Arduino D0 (RX)
2. Disconnect HC-05 RXD from Arduino D1 (TX)
3. Upload your code via Arduino IDE
4. Reconnect HC-05 TXD to D0 and RXD to D1
5. Power on and test via Bluetooth

---

*Built by Dynamac Robotics Club — Embedded Systems Division*
