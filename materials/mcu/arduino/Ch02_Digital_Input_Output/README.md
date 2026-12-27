# Ch02_Digital_Input_Output

## Purpose
LEDs, buttons, grouped output patterns, 7-segment, LCD 16x2 and interesting digital mini-projects.

## Subfolders
- Ch02_1_Digital_Output - 10 examples
- Ch02_2_Digital_Input - 10 examples
- Ch02_3_Digital_Output_PortD - 10 examples
- Ch02_4_Digital_Output_Input_PortD_PortB - 10 examples
- Ch02_5_Digital_Output_PortD_7SegmentCC_CA - 10 examples
- Ch02_6_Digital_Output_Input_PortD_PortB_7SegmentCC_CA - 10 examples
- Ch02_7_LCD_2x16 - 10 examples
- Ch02_8_LCD_2x16_Serial - 10 examples
- Ch02_9_Interesting_IO - 10 examples

## Typical Pins
Common digital outputs: D2-D13. Buttons often on D2-D7. LCD 4-bit uses several digital pins together.

## Libraries
LiquidCrystal in LCD lessons.

## What To Connect
LEDs, push buttons, 7-segment display, LCD 16x2, relay, buzzer, sensors, L298N.

## Arduino Uno Notes
Some subchapters use AVR-style ideas such as Port D and Port B, which are natural for Arduino Uno and ATmega328P lessons.

## Quick Advice
- Keep GND common between Arduino and every external module.
- On Uno, PWM is only on a limited set of pins.
- Be careful with D0 and D1 because they are shared with USB serial.
