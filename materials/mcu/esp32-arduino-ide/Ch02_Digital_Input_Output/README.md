# Ch02_Digital_Input_Output

## Purpose
LEDs, buttons, 7-segment, LCD 16x2 and small digital mini-projects.

## Subfolders
- Ch02_1_Digital_Output - 10 examples
- Ch02_2_Digital_Input - 10 examples
- Ch02_3_Digital_Output_Port - 10 examples
- Ch02_4_Digital_Output_Input_Port_Port - 10 examples
- Ch02_5_7SegmentCC_CA - 10 examples
- Ch02_6_7SegmentCC_CA_With_Buttons - 10 examples
- Ch02_7_LCD_2x16 - 10 examples
- Ch02_8_LCD_2x16_Serial - 10 examples
- Ch02_9_Interesting_IO - 10 examples

## Typical Pins
Common outputs: GPIO2, 4, 5, 18, 19, 21, 22, 23. Common buttons: GPIO13, 14, 25, 26, 27.

## Libraries
LiquidCrystal for 4-bit LCD. Most LED/7-segment examples are direct GPIO without extra libraries.

## What To Connect
LEDs with resistors, push buttons, 7-segment CC/CA, LCD 16x2, buzzer/relay/sensors for interesting I/O.

## ESP32-WROOM Notes
ESP32 does not have AVR-style PORTB or PORTD semantics, so the port chapters are pedagogical grouped-output lessons, not direct AVR register work.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
