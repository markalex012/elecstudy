# Ch13_WebServer

## Purpose
HTTP control pages, LED/PWM/ADC/servo dashboards and browser-based control stations.

## Subfolders
- Ch13_WebServer_1_Simple - 10 examples
- Ch13_WebServer_2_Average - 10 examples
- Ch13_WebServer_3_Advanced - 10 examples

## Typical Pins
Common controlled outputs: GPIO2, 4, 5, 13. ADC often on GPIO34.

## Libraries
WiFi, WebServer, ESP32Servo, Adafruit SSD1306 in some mixed projects.

## What To Connect
ESP32 on WiFi plus browser, optional LEDs, RGB, servo, sensor.

## ESP32-WROOM Notes
The course uses the simple synchronous WebServer model, which is easier for beginners than async frameworks.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
