# Quick Setup Guide

This guide will help you get your Bluetooth Remote-Controlled Rover up and running quickly.

## ⚡ Quick Start (5 Minutes)

### Step 1: Hardware Assembly
1. Connect all components according to the [pin mapping table](README.md#pin-mapping)
2. **Important:** Ensure L298N jumpers are installed on ENA and ENB pins
3. Connect 9V battery to L298N power input
4. Double-check all connections against the [circuit diagram](hardware/schematic.png)

### Step 2: Upload Code
1. **DISCONNECT** HC-05 TX/RX wires from D0/D1
2. Open `src/bluetooth_rover/bluetooth_rover.ino` in Arduino IDE
3. Select **Board: Arduino UNO** and the correct **Port**
4. Click **Upload**
5. Wait for "Done uploading"
6. **RECONNECT** HC-05 TX/RX wires to D0/D1

### Step 3: Pair Smartphone
1. Turn on Bluetooth on your smartphone
2. Search for "HC-05" in Bluetooth settings
3. Enter PIN: **1234** or **0000**
4. Install a Bluetooth controller app (see [recommendations](docs/bluetooth-communication.md#recommended-smartphone-apps))

### Step 4: Test!
1. Open your Bluetooth controller app
2. Connect to HC-05
3. Send command **'F'** → Robot moves forward
4. Send command **'S'** → Robot stops
5. Test other commands (B, L, R) and speed levels (0-9)

## 🔧 Troubleshooting

### Robot doesn't move
- Check battery voltage (should be 7-12V)
- Verify L298N ENA/ENB jumpers are installed
- Confirm all motor wires are connected to L298N OUT terminals

### Can't pair with HC-05
- Ensure HC-05 LED is blinking (power is on)
- Try both PINs: 1234 and 0000
- Power cycle the rover

### Commands don't work
- Verify HC-05 TX → Arduino D0 (RX)
- Verify HC-05 RX → Arduino D1 (TX)
- Check that your app sends single-character commands

### Upload fails
- **Disconnect HC-05 from D0/D1 before uploading!**
- This is the most common issue

## 📱 Recommended Apps

**Android:**
- [Bluetooth RC Controller](https://play.google.com/store/apps/details?id=braulio.calle.bluetoothRCcontroller) — Best for beginners
- [Arduino Bluetooth Controller](https://play.google.com/store/apps/details?id=com.broxcode.arduinobluetoothfree) — Gamepad style
- [Bluetooth Serial Terminal](https://play.google.com/store/apps/details?id=de.kai_morich.serial_bluetooth_terminal) — Best for debugging

## 📚 Documentation

- **[README.md](README.md)** — Complete project documentation
- **[docs/components.md](docs/components.md)** — Bill of materials
- **[docs/circuit-diagram.md](docs/circuit-diagram.md)** — Detailed wiring guide
- **[docs/bluetooth-communication.md](docs/bluetooth-communication.md)** — Pairing and command reference

---

**Need Help?** Open an issue or check the [troubleshooting section](docs/bluetooth-communication.md#troubleshooting)!
