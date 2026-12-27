# Ch01_Basics_ESP32

## Purpose
First contact with ESP32-WROOM: Serial, onboard LED, uptime, random numbers, chip info and simple console work.

## Subfolders
- This chapter currently keeps its examples directly in the chapter folder.

## Typical Pins
GPIO2 for built-in LED when available; USB Serial for monitor.

## Libraries
Core only: Arduino core, Serial.

## What To Connect
ESP32-WROOM board and USB cable.

## ESP32-WROOM Notes
Good zero-level entry chapter. Some ESP32 boards have inverted or different built-in LED wiring.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
