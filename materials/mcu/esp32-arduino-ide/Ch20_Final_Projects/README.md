# Ch20_Final_Projects

## Purpose
Mixed capstone projects combining WiFi, BLE, ESP-NOW, sensors, displays, servo, touch and storage.

## Subfolders
- Ch20_Final_Projects_1_Simple - 10 examples
- Ch20_Final_Projects_2_Average - 10 examples
- Ch20_Final_Projects_3_Advanced - 10 examples

## Typical Pins
Project-dependent, typically drawn from the stable course defaults: 2/4/5/13/21/22/23/34.

## Libraries
Mixed: WiFi, WebServer, BLE, BluetoothSerial, Preferences, ESP32Servo, display libs, esp_now.

## What To Connect
Chosen project hardware bundle.

## ESP32-WROOM Notes
This chapter intentionally reuses ideas from earlier chapters in more integrated forms.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
