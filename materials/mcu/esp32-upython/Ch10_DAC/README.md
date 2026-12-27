# Ch10 DAC

## Goal

- analog output with ESP32 DAC, waveforms, audio-style experiments, ADC-to-DAC ideas

## Typical Pins

- `GPIO25`
- `GPIO26`

## Main Modules

- `machine.DAC`
- `machine.ADC`
- `machine.Pin`
- `time`

## What To Connect

- oscilloscope or multimeter
- speaker amp or DAC-friendly load if testing audio ideas
- potentiometer for ADC-to-DAC demos

## Notes

- the safest lessons start with DC levels before waveform experiments
- avoid driving a speaker directly from the pin
