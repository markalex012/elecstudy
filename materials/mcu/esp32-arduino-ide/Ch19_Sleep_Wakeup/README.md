# Ch19_Sleep_Wakeup

## Purpose
Light sleep, deep sleep, timer wakeup, GPIO wakeup, touch wakeup, RTC memory and sleep nodes.

## Subfolders
- Ch19_Sleep_Wakeup_1_Simple - 10 examples
- Ch19_Sleep_Wakeup_2_Average - 10 examples
- Ch19_Sleep_Wakeup_3_Advanced - 10 examples

## Typical Pins
Common wake sources: GPIO13 for ext0 button, T0(GPIO4) for touch wake, ADC on GPIO34 for sensor snapshots.

## Libraries
Core sleep APIs, plus optional WiFi, BluetoothSerial, OLED, LCD, ESP32Servo.

## What To Connect
ESP32 board, optional button, touch pad, LED, servo, display.

## ESP32-WROOM Notes
Sleep examples are especially useful for explaining RTC memory and low-power design, but current draw depends strongly on the dev board hardware.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
