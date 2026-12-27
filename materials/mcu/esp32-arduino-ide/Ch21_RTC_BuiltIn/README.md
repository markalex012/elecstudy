# Ch21_RTC_BuiltIn

## Purpose
ESP32 internal RTC synced from NTP, clocks, schedules, alarms, time dashboards and RTC-aware systems.

## Subfolders
- Ch21_RTC_BuiltIn_1_Simple - 10 examples
- Ch21_RTC_BuiltIn_2_Average - 10 examples
- Ch21_RTC_BuiltIn_3_Advanced - 10 examples

## Typical Pins
Mostly WiFi + time.h. Mixed examples use GPIO2, LCD pins, OLED I2C pins and servo on GPIO13.

## Libraries
WiFi, time.h, Preferences, BluetoothSerial, BLE, WebServer, LiquidCrystal, Adafruit SSD1306.

## What To Connect
ESP32 with WiFi access, optional LCD/OLED/servo/LED.

## ESP32-WROOM Notes
This is not the same as an external battery-backed RTC chip. The internal RTC is usually synced over WiFi/NTP in this chapter.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
