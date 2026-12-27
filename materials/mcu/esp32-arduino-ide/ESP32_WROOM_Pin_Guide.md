# ESP32 WROOM Pin Guide

## Safe Pins For General Digital Output
- `GPIO13`
- `GPIO14`
- `GPIO18`
- `GPIO19`
- `GPIO21`
- `GPIO22`
- `GPIO23`
- `GPIO25`
- `GPIO26`
- `GPIO27`
- `GPIO32`
- `GPIO33`

## Safe Pins For Buttons And Digital Input
- `GPIO13`
- `GPIO14`
- `GPIO25`
- `GPIO26`
- `GPIO27`
- `GPIO32`
- `GPIO33`
- `GPIO34`
- `GPIO35`

## Input-Only Pins
- `GPIO34`
- `GPIO35`
- `GPIO36`
- `GPIO39`

Use these for:
- potentiometers
- analog sensors
- digital input only

Do not use these for:
- `digitalWrite`
- PWM output
- servo output

## Common ADC Pins In This Course
- `GPIO32`
- `GPIO33`
- `GPIO34`
- `GPIO35`

## Built-In DAC Pins
- `GPIO25`
- `GPIO26`

## Common I2C Pins In This Course
- `SDA = GPIO21`
- `SCL = GPIO22`

## Common SPI Pins In This Course
- `SCK = GPIO18`
- `MISO = GPIO19`
- `MOSI = GPIO23`
- `CS = depends on module, often GPIO5 or GPIO27`

## Common UART Pins In This Course
- `Serial` uses USB connection
- `Serial2 RX = GPIO16`
- `Serial2 TX = GPIO17`

## Touch Pins Used In This Course
- `T0 = GPIO4`
- `T3 = GPIO15`
- `T4 = GPIO13`
- `T5 = GPIO12`

## Boot Strapping Pins
These pins need extra care during reset and boot:
- `GPIO0`
- `GPIO2`
- `GPIO4`
- `GPIO5`
- `GPIO12`
- `GPIO15`

This does not mean they are forbidden.
It means:
- avoid strong pull-up or pull-down circuits unless you understand the boot effect
- avoid connecting hardware that forces the wrong logic level during reset
- test these pins on the actual classroom board before building a full lesson around them

## Flash Pins
Avoid using these pins in normal lessons:
- `GPIO6`
- `GPIO7`
- `GPIO8`
- `GPIO9`
- `GPIO10`
- `GPIO11`

These are usually connected internally to flash memory on ESP32-WROOM modules.

## Recommended Classroom Defaults

### LEDs
- `GPIO2`
- `GPIO4`
- `GPIO5`
- `GPIO18`
- `GPIO19`

### Buttons
- `GPIO13`
- `GPIO14`
- `GPIO25`
- `GPIO26`
- `GPIO27`

### Potentiometers And Analog Sensors
- `GPIO32`
- `GPIO33`
- `GPIO34`
- `GPIO35`

### Servo
- `GPIO13`

### RGB LED
- `GPIO2`
- `GPIO4`
- `GPIO5`

### LCD 4-bit
- follow the course examples exactly because several GPIO are needed together

## Practical Notes
- Always connect all module grounds to ESP32 ground.
- Use a separate supply for motors and larger servos.
- If a board behaves strangely at boot, first check what is connected to strapping pins.
- For beginner labs, prefer the safe group:
- `13, 14, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33`
