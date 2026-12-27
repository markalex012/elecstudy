# Ch22_I2S

## Purpose
Digital audio output/input, waveform generation, I2S mic reading, audio meters, BLE/Web/I2S combinations.

## Subfolders
- Ch22_I2S_1_Simple - 10 examples
- Ch22_I2S_2_Average - 10 examples
- Ch22_I2S_3_Advanced - 10 examples

## Typical Pins
I2S pin matrix depends on your DAC/amp/mic module. The lessons focus on driver setup more than one fixed pinout.

## Libraries
driver/i2s.h, plus optional WiFi, BLE, BluetoothSerial, Preferences, Adafruit SSD1306.

## What To Connect
I2S DAC/amp or speaker board for TX lessons, I2S microphone such as INMP441 for RX lessons, optional OLED.

## ESP32-WROOM Notes
For real lab use you may need to add explicit i2s_pin_config_t mapping for your exact module breakout.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
