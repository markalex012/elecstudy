# Ch13 I2S

## Goal

- digital audio input and output, mic capture, WAV playback, loopback and audio events

## Typical Pins

- example TX set used in the course: `SCK = GPIO14`, `WS = GPIO15`, `SD = GPIO22`
- example RX set used in the course: `SCK = GPIO14`, `WS = GPIO15`, `SD = GPIO32`
- alternate TX examples may use `GPIO26` and `GPIO25`

## Main Modules

- `machine.I2S` if the firmware build supports it
- `machine.Pin`
- `time`

## What To Connect

- I2S microphone
- I2S DAC or amplifier
- optional speaker and storage for WAV examples

## Notes

- this is one of the most firmware-sensitive chapters in the course
- always test the exact MicroPython build and audio module before class
