# Ch18_FreeRTOS_Dual_Core

## Purpose
Tasks, queues, mutexes, task notifications, pinned cores and combined control stations.

## Subfolders
- Ch18_FreeRTOS_Dual_Core_1_Simple - 10 examples
- Ch18_FreeRTOS_Dual_Core_2_Average - 10 examples
- Ch18_FreeRTOS_Dual_Core_3_Advanced - 10 examples

## Typical Pins
Mostly logic-focused; visible outputs usually on GPIO2/4/5, buttons on GPIO13/14/27, ADC on GPIO34.

## Libraries
Core FreeRTOS APIs, plus optional WiFi/OLED/servo.

## What To Connect
ESP32 board, optional LEDs, buttons, OLED, servo, network.

## ESP32-WROOM Notes
ESP32 makes RTOS concepts teachable in Arduino IDE without switching toolchains.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
