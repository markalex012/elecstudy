# Ch15 Sockets WebServer

## Goal

- raw sockets, tiny HTTP servers, status pages, forms and web control ideas

## Typical Pins

- no dedicated pins for the server itself
- optional control outputs often use `GPIO2`, `GPIO18`, `GPIO25`, `GPIO26`

## Main Modules

- `socket`
- `network`
- `machine.Pin`
- optional `uasyncio` in later expansions

## What To Connect

- WiFi network
- browser on the same network
- optional LED, servo, RGB LED, sensors

## Notes

- MicroPython web lessons are more raw and educational than Arduino IDE web abstractions
- a great chapter for showing how HTTP really looks under the hood
