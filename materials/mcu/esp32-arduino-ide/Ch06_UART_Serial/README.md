# Ch06_UART_Serial

## Purpose
Simplex, half duplex, full duplex, Serial2, command protocols and UART devices.

## Subfolders
- Ch06_UART_Serial_1_Simple - 10 examples
- Ch06_UART_Serial_2_Average - 10 examples
- Ch06_UART_Serial_3_Advanced - 10 examples
- Ch06_UART_Serial_4_Devices - 10 examples

## Typical Pins
USB Serial for Serial. Typical Serial2 mapping in lessons: RX2=16, TX2=17.

## Libraries
LiquidCrystal in LCD-linked examples. Core Serial/HardwareSerial only for most tasks.

## What To Connect
ESP32 board, Serial Monitor, optional GSM/GPS/RFID/DFPlayer/ESP-01/HC-05 modules.

## ESP32-WROOM Notes
ESP32 has multiple hardware UARTs, which is a major difference from Arduino Uno.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
