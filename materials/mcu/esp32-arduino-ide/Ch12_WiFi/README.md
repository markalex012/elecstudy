# Ch12_WiFi

## Purpose
Station/AP basics, scanning, status, dashboards and WiFi-driven device control.

## Subfolders
- Ch12_WiFi_1_Simple - 10 examples
- Ch12_WiFi_2_Average - 10 examples
- Ch12_WiFi_3_Advanced - 10 examples

## Typical Pins
Mostly network-side lessons; output devices typically on GPIO2/4/5 and sensors on GPIO34.

## Libraries
WiFi.

## What To Connect
ESP32-WROOM and a 2.4 GHz WiFi network; optional LEDs/OLED/LCD.

## ESP32-WROOM Notes
Examples use placeholder SSID/password and should be adapted before upload.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
