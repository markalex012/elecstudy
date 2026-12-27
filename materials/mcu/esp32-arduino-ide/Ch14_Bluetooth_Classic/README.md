# Ch14_Bluetooth_Classic

## Purpose
BluetoothSerial terminal control, LED/PWM/servo/motor and mixed control consoles.

## Subfolders
- Ch14_Bluetooth_Classic_1_Simple - 10 examples
- Ch14_Bluetooth_Classic_2_Average - 10 examples
- Ch14_Bluetooth_Classic_3_Advanced - 10 examples

## Typical Pins
Mostly wireless logic plus outputs on GPIO2, 4, 5 and servo on GPIO13.

## Libraries
BluetoothSerial, ESP32Servo where needed.

## What To Connect
ESP32 and a phone or PC with Bluetooth terminal app.

## ESP32-WROOM Notes
Bluetooth Classic is ESP32-specific and not available on many smaller boards.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
