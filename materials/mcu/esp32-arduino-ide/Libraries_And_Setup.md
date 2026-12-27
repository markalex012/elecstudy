# Libraries And Setup

## Board
- Target board: `ESP32-WROOM`
- Arduino IDE board package: `esp32 by Espressif Systems`
- Typical board selection: `ESP32 Dev Module`

## Before First Upload
1. Install the `esp32` board package in Arduino IDE.
2. Select the correct COM port.
3. Select `ESP32 Dev Module`.
4. Use `115200` baud in Serial Monitor unless the sketch says otherwise.
5. If upload fails, hold the `BOOT` button during the start of upload on some boards.

## Core Libraries Usually Already Available
- `WiFi.h`
- `Wire.h`
- `SPI.h`
- `WebServer.h`
- `Preferences.h`
- `BluetoothSerial.h`
- `time.h`
- `esp_now.h`
- `driver/i2s.h`

## External Libraries Used In The Course
- `ESP32Servo`
- `OneWire`
- `DallasTemperature`
- `LiquidCrystal_I2C`
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `RTClib`
- `Adafruit BMP280 Library`
- `MFRC522`

## Libraries By Chapter

### Ch01_Basics_ESP32
- No extra libraries

### Ch02_Digital_Input_Output
- `LiquidCrystal`

### Ch03_PWM_LEDC
- `ESP32Servo`

### Ch04_ADC
- `ESP32Servo`
- `LiquidCrystal`
- `SevSeg`

### Ch05_Interrupts
- `ESP32Servo`

### Ch06_UART_Serial
- `LiquidCrystal`

### Ch07_SPI
- `MFRC522`
- `SD`

### Ch08_I2C
- `LiquidCrystal_I2C`
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `RTClib`
- `Adafruit BMP280 Library`

### Ch09_OneWire
- `OneWire`
- `DallasTemperature`
- `LiquidCrystal`
- `Adafruit GFX Library`
- `Adafruit SSD1306`

### Ch10_DAC
- Usually no extra libraries
- Some mixed examples also use `Adafruit SSD1306`

### Ch11_Touch_Pins
- `ESP32Servo`
- `Adafruit GFX Library`
- `Adafruit SSD1306`

### Ch12_WiFi
- No extra libraries beyond ESP32 core

### Ch13_WebServer
- `ESP32Servo`
- `Adafruit GFX Library`
- `Adafruit SSD1306`

### Ch14_Bluetooth_Classic
- `ESP32Servo`

### Ch15_BLE
- `ESP32Servo`
- `Adafruit GFX Library`
- `Adafruit SSD1306`

### Ch16_Preferences_EEPROM_NVS
- `ESP32Servo`
- `Adafruit GFX Library`
- `Adafruit SSD1306`

### Ch17_ESP_NOW
- `ESP32Servo`
- `LiquidCrystal`
- `Adafruit GFX Library`
- `Adafruit SSD1306`

### Ch18_FreeRTOS_Dual_Core
- `ESP32Servo`
- `Adafruit GFX Library`
- `Adafruit SSD1306`

### Ch19_Sleep_Wakeup
- `ESP32Servo`
- `LiquidCrystal`
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `BluetoothSerial`

### Ch20_Final_Projects
- Mixed set from previous chapters
- Most often: `ESP32Servo`, `Preferences`, `Adafruit SSD1306`, `MFRC522`

### Ch21_RTC_BuiltIn
- `LiquidCrystal`
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `ESP32Servo`
- `Preferences`

### Ch22_I2S
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `Preferences`
- `BluetoothSerial`

## Classroom Advice
- Install all external libraries before the course starts.
- Test one sketch from each major hardware family before a lesson:
- PWM
- ADC
- I2C OLED
- OneWire
- WiFi/WebServer
- BLE
- ESP-NOW
- I2S
- Keep one tested `ESP32 Dev Module` setup profile in Arduino IDE for all students.

