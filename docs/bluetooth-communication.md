# Bluetooth Communication Guide

This document explains how to pair your smartphone with the HC-05 Bluetooth module and control the rover wirelessly.

## Communication Architecture

![Bluetooth Communication Flow](bluetooth_rover_communication_flow.png)

The diagram above shows the complete communication flow from smartphone to motors, including the Bluetooth pairing, serial protocol, and motor control stages.

## Table of Contents
- [HC-05 Pairing Instructions](#hc-05-pairing-instructions)
- [Recommended Smartphone Apps](#recommended-smartphone-apps)
- [Command Reference Table](#command-reference-table)
- [Troubleshooting](#troubleshooting)

## HC-05 Pairing Instructions

Follow these steps to pair your smartphone with the HC-05 Bluetooth module:

### Step 1: Power On the Rover
1. Ensure the 9V battery is connected to the L298N motor driver
2. The HC-05 module's LED should start blinking (indicating it's in pairing mode)
3. If the LED blinks rapidly (~5 times per second), it's ready to pair

### Step 2: Enable Bluetooth on Your Smartphone
1. Open your smartphone's **Settings**
2. Navigate to **Bluetooth** settings
3. Turn on Bluetooth if it's not already enabled

### Step 3: Search for Devices
1. In the Bluetooth settings, tap **Search for Devices** or **Scan for Devices**
2. Wait for the HC-05 to appear in the list of available devices
3. The device name will typically be **"HC-05"** or **"REDS"** (depending on firmware)

### Step 4: Pair with HC-05
1. Tap on the **HC-05** device name
2. When prompted for a PIN, enter one of the following:
   - **1234** (most common default)
   - **0000** (alternative default)
3. Wait for the pairing process to complete
4. Once paired, the HC-05 LED will change to a slow blink (~1 time per 2 seconds)

### Step 5: Open Control App
1. Launch a Bluetooth controller app (see recommendations below)
2. Connect to the **HC-05** device from within the app
3. You're now ready to send commands!

## Recommended Smartphone Apps

### For Android

#### 1. **Bluetooth RC Controller** (Recommended)
- **Download:** [Google Play Store](https://play.google.com/store/apps/details?id=braulio.calle.bluetoothRCcontroller)
- **Features:** 
  - Simple button interface (Forward, Backward, Left, Right, Stop)
  - Configurable button commands
  - Speed control slider
- **Setup:** 
  - Connect to HC-05
  - Configure buttons to send 'F', 'B', 'L', 'R', 'S'
  - Use speed slider to send '0'-'9'

#### 2. **Arduino Bluetooth Controller**
- **Download:** [Google Play Store](https://play.google.com/store/apps/details?id=com.broxcode.arduinobluetoothfree)
- **Features:**
  - D-pad style controls
  - Gamepad mode
  - Voice commands (optional)
- **Setup:**
  - Select "Switch Mode" or "Button Mode"
  - Map buttons to corresponding commands

#### 3. **Bluetooth Serial Terminal**
- **Download:** [Google Play Store](https://play.google.com/store/apps/details?id=de.kai_morich.serial_bluetooth_terminal)
- **Features:**
  - Keyboard input for manual command testing
  - Real-time serial monitor (see Arduino responses)
  - Great for debugging
- **Setup:**
  - Connect to HC-05
  - Type commands manually (F, B, L, R, S, etc.)

### For iOS

**Note:** iOS has stricter Bluetooth limitations. The HC-05 uses Bluetooth Classic (SPP), which is not directly supported by most iOS apps. Consider:
- Using an **HM-10** (Bluetooth Low Energy) module instead for iOS compatibility
- Or use an Android device for control

## Command Reference Table

The rover responds to the following single-character commands:

| Command | Action | Speed | Description |
|---------|--------|-------|-------------|
| `F` | Forward | Full | Both motors rotate forward at default speed (PWM 200) |
| `B` | Backward | Full | Both motors rotate backward at default speed (PWM 200) |
| `L` | Turn Left | Full | Left motor backward, right motor forward (spin turn) |
| `R` | Turn Right | Full | Left motor forward, right motor backward (spin turn) |
| `S` | Stop | 0 | Both motors stop immediately |
| `f` | Forward | Slow | Both motors forward at slow speed (PWM 120) |
| `b` | Backward | Slow | Both motors backward at slow speed (PWM 120) |
| `0` | Speed Adjust | 0 | Set speed to 0 (stopped) |
| `1` | Speed Adjust | Variable | Set speed to level 1 (PWM ~28) |
| `2` | Speed Adjust | Variable | Set speed to level 2 (PWM ~57) |
| `3` | Speed Adjust | Variable | Set speed to level 3 (PWM ~85) |
| `4` | Speed Adjust | Variable | Set speed to level 4 (PWM ~113) |
| `5` | Speed Adjust | Variable | Set speed to level 5 (PWM ~142) |
| `6` | Speed Adjust | Variable | Set speed to level 6 (PWM ~170) |
| `7` | Speed Adjust | Variable | Set speed to level 7 (PWM ~198) |
| `8` | Speed Adjust | Variable | Set speed to level 8 (PWM ~227) |
| `9` | Speed Adjust | Variable | Set speed to level 9 (PWM 255 - MAX) |

### Command Behavior Details

- **Direction Commands (F, B, L, R, S):** Executed immediately upon receipt. The rover will continue moving in that direction until a new command is sent.

- **Slow Speed Commands (f, b):** Useful for precise navigation or delicate maneuvers. Sets speed to 120 (vs. default 200).

- **Speed Adjustment (0-9):** Changes the `currentSpeed` variable. You must send a direction command (F, B, L, R) afterward to apply the new speed to motor movement.

- **Stop Command (S):** Emergency stop. Sets all motor pins LOW and PWM to 0.

### Example Command Sequences

**Accelerate Forward:**
```
5 → F → 7 → 9
```
Start at medium speed (5), move forward (F), increase to speed 7, then max speed (9).

**Slow Turn:**
```
2 → L
```
Set slow speed (2), then turn left (L).

**Emergency Stop:**
```
S
```
Immediate stop, regardless of current speed or direction.

## Serial Monitor Feedback

If you have the Arduino connected to a computer via USB while testing, open the **Serial Monitor** (Tools → Serial Monitor, 9600 baud) to see real-time feedback:

```
=================================
Bluetooth Rover - READY
Dynamac Robotics Club
=================================
Waiting for Bluetooth commands...

Received: F → Moving FORWARD (full speed)
Received: 5 → Speed set to level 5 (PWM: 142)
Received: L → Turning LEFT
Received: S → STOPPED
```

This is extremely helpful for debugging and confirming command reception.

## ⚠️ Important: Code Upload Procedure

**CRITICAL:** The HC-05 TX/RX pins (connected to Arduino D0/D1) **MUST be disconnected** before uploading code to the Arduino!

### Why?
Arduino pins D0 (RX) and D1 (TX) are used for USB serial communication during code upload. If the HC-05 is connected, it interferes with the upload process, causing errors like:
```
avrdude: stk500_recv(): programmer is not responding
```

### Correct Upload Procedure:
1. **Disconnect** HC-05 TXD wire from Arduino D0 (RX)
2. **Disconnect** HC-05 RXD wire from Arduino D1 (TX)
3. Open `bluetooth_rover.ino` in Arduino IDE
4. Select **Board:** Arduino UNO
5. Select correct **Port**
6. Click **Upload**
7. Wait for "Done uploading" message
8. **Reconnect** HC-05 TXD to D0 and RXD to D1
9. Disconnect USB (if using battery power)
10. Pair smartphone and test via Bluetooth

## Troubleshooting

### Problem: Cannot find HC-05 during Bluetooth scan
**Solutions:**
- Ensure the 9V battery is connected and has sufficient charge
- Check that the HC-05 LED is blinking (indicates it's on and in pairing mode)
- Power cycle the rover (disconnect and reconnect battery)
- Move smartphone closer to the rover (Bluetooth range: ~10 meters)

### Problem: Pairing fails or asks for incorrect PIN
**Solutions:**
- Try default PINs: **1234** or **0000**
- Remove previous pairing from smartphone Bluetooth settings and re-pair
- Some HC-05 modules have custom firmware; check documentation

### Problem: Connected but commands don't work
**Solutions:**
- Verify HC-05 TX is connected to Arduino D0 (RX)
- Verify HC-05 RX is connected to Arduino D1 (TX)
- Check that your app is sending the correct single-character commands
- Use Serial Monitor to confirm Arduino is receiving commands
- Ensure app baud rate matches Arduino code (9600)

### Problem: Upload failed error during code upload
**Solution:**
- **Disconnect HC-05 TX/RX wires from D0/D1** before uploading!
- This is the #1 most common mistake

### Problem: Motors don't respond to commands
**Solutions:**
- Check battery voltage (9V battery may be depleted)
- Verify all L298N connections (IN1-IN4, ENA, ENB)
- Check that L298N jumpers are installed on ENA/ENB pins (enables PWM control)
- Test motor driver by manually connecting IN pins to 5V/GND

### Problem: Robot only moves in one direction
**Solutions:**
- One motor may be disconnected or wired incorrectly
- Check polarity of motor connections to L298N OUT terminals
- Swap motor wires if a motor spins in the wrong direction

---

*Built by Dynamac Robotics Club — Embedded Systems Division*
