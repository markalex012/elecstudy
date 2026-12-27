# Ch17_ESP_NOW

## Purpose
Peer-to-peer ESP32 messaging, callbacks, packets, remote control, dashboards and bidirectional systems.

## Subfolders
- Ch17_ESP_NOW_1_Simple - 10 examples
- Ch17_ESP_NOW_2_Average - 10 examples
- Ch17_ESP_NOW_3_Advanced - 10 examples

## Typical Pins
Requires at least two ESP32 boards. Outputs usually on GPIO2/4/5, servo on GPIO13, ADC on GPIO34, LCD/OLED on their normal buses.

## Libraries
WiFi, esp_now, ESP32Servo, Wire, display libraries depending on example.

## What To Connect
Two ESP32 boards minimum, optional LEDs/RGB/servo/OLED/LCD.

## ESP32-WROOM Notes
ESP-NOW lessons assume WiFi STA mode even though no router is required.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
