# C8051F380 Pin Guide

## Main Ports

- `P0`
- `P1`
- `P2`
- `P3`

## Practical Guidance

- LEDs and simple outputs often live on `P0` or `P2`
- buttons and switches are commonly placed on `P1`
- communication peripherals must be documented together with crossbar setup

## Important Reminder

- on `C8051F380`, port mode registers and crossbar configuration are part of the hardware map
- future examples should always list both the physical pin and the register setup
