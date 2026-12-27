# Ch12 OneWire

## Goal

- dedicated OneWire chapter for C8051F380
- DS18B20 temperature work, ROM operations, matched sensors, templates for EEPROM/ID devices, and mixed LCD/TM1637 scenarios

## Subchapters

- `Ch12_OneWire_1_Simple`
- `Ch12_OneWire_2_Average`
- `Ch12_OneWire_3_Advanced`

## Typical Pins

- OneWire data line examples use `P1.2`
- status LED examples usually use `P0.5`
- LCD examples reuse the existing `4-bit LCD` helper
- TM1637 examples reuse the existing TM1637 helper

## Libraries / Headers

- `compiler_defs.h`
- `C8051F380_defs.h`
- local `functions.*`
- local `onewire.*`
- local `ds18b20.*`
- optional `LCD_Func4bit.*`
- optional `tm1637_7seg.*`

## What To Connect

- DS18B20 or DS18S20
- optional second DS18B20 on the same bus
- optional TM1637 display
- optional LCD `2x16`
- optional iButton / ROM-based OneWire device for identification templates
