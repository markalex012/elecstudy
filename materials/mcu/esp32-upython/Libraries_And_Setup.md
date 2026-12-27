# Libraries And Setup

## Recommended Board

- ESP32-WROOM development board

## Recommended Tools

- Thonny IDE
- MicroPython firmware for ESP32
- USB cable with data lines

## First-Time Setup

1. Install Thonny.
2. Flash MicroPython firmware to the ESP32.
3. In Thonny, choose the MicroPython interpreter for ESP32.
4. Test the REPL with a simple `print("hello")`.

## Core Modules Used In This Course

These are usually included with MicroPython firmware:

- `machine`
- `time`
- `os`
- `network`
- `socket`
- `uasyncio`
- `ubluetooth`
- `onewire`
- `ds18x20`
- `ntptime`

## Modules That May Depend On Firmware Build

- `ubluetooth`
- `I2S` support
- `ESP-NOW` support
- some advanced sleep or touch options

## Chapter Setup Notes

### `Ch01_Basics_REPL_boot_main`
- no extra hardware needed

### `Ch02_Digital_Input_Output`
- LEDs, resistors, buttons
- optional `7-segment`, `LCD 2x16`, buzzer, relay, PIR, tilt, and `L298N`

### `Ch03_PWM`
- LEDs, RGB LED, buzzer, DC motor driver, servo motor

### `Ch04_ADC`
- potentiometers and analog sensors

### `Ch05_Interrupts_Timers`
- buttons, LEDs, optional buzzer and motors

### `Ch06_UART`
- UART partner device or USB serial monitor

### `Ch07_SPI`
- shift registers, SPI displays, ADCs, SD card, RFID modules depending on lesson

### `Ch08_I2C`
- LCD backpack, OLED, RTC, PCF8574, EEPROM, BMP280 depending on lesson

### `Ch09_OneWire`
- DS18B20 and a `4.7k` pull-up resistor

### `Ch10_DAC`
- oscilloscope, speaker amp, or analog measurement setup is helpful

### `Ch11_Touch_Pins`
- touch pads or simple conductive surfaces

### `Ch12_RTC_NTP`
- WiFi for NTP examples

### `Ch13_I2S`
- I2S microphone or I2S DAC/amplifier module

### `Ch14_WiFi`
- local WiFi network

### `Ch15_Sockets_WebServer`
- WiFi network and browser

### `Ch16_BLE`
- phone or BLE-capable client

### `Ch17_FileSystem`
- no extra hardware needed

### `Ch18_uasyncio`
- no extra hardware needed

### `Ch19_ESP_NOW`
- two ESP32 boards when moving past concept-only examples

### `Ch20_Sleep_Wakeup`
- buttons, touch pads, or RTC wake scenarios depending on lesson

### `Ch21_Final_Projects`
- mixed hardware from previous chapters

## Teaching Advice

- For new students, keep the order `Ch01` to `Ch12` before branching into wireless and advanced system topics.
- For chapters with firmware-sensitive support, test one representative example on the actual board image before class.
