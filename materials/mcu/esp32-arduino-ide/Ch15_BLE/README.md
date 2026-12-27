# Ch15_BLE

## Purpose
GATT basics, read/write/notify characteristics, BLE dashboards and mixed sensor/control examples.

## Subfolders
- Ch15_BLE_1_Simple - 10 examples
- Ch15_BLE_2_Average - 10 examples
- Ch15_BLE_3_Advanced - 10 examples

## Typical Pins
Output and sensor pins follow the same course defaults: 2/4/5 for LEDs, 13 for servo, 34 for ADC, touch pins for touch tasks.

## Libraries
BLEDevice, BLEServer, BLEUtils, BLE2902, ESP32Servo, OLED libs in mixed lessons.

## What To Connect
ESP32 and phone BLE scanner app.

## ESP32-WROOM Notes
This chapter uses the classic ESP32 BLE API, which is good for teaching service/characteristic structure.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
