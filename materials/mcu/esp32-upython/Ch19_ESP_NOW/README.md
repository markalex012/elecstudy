# Ch19 ESP NOW

## Goal

- peer-to-peer packet exchange, sender/receiver logic, remote triggers and short wireless control messages

## Typical Pins

- no dedicated ESP-NOW signal pins
- optional attached hardware often uses LED `GPIO2`, ADC `GPIO34`, RGB `GPIO25/26/27`, servo `GPIO18`

## Main Modules

- `network`
- `espnow` if the firmware build supports it
- `machine.Pin`
- `machine.ADC`
- `machine.PWM`
- `time`

## What To Connect

- ideally two ESP32-WROOM boards
- optional LEDs, sensors, RGB LED, servo

## Notes

- one of the most firmware-sensitive chapters in the whole course
- always verify the exact firmware image on the real classroom boards
