# Libraries And Setup

## Board
- Target board: `Arduino Uno`
- Arduino IDE board selection: `Arduino Uno`
- Main MCU family used in the course: `ATmega328P`

## Before First Upload
1. Select `Arduino Uno` in Arduino IDE.
2. Select the correct COM port.
3. Use `9600` or `115200` baud in Serial Monitor according to the sketch.
4. Install external libraries before starting mixed sensor chapters.

## Core Libraries Usually Already Available
- `SPI.h`
- `Wire.h`
- `LiquidCrystal.h`
- `Servo.h`
- `SoftwareSerial.h`

## External Libraries Used In The Course
- `LiquidCrystal_I2C`
- `RTClib`
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `Adafruit BMP280 Library`
- `OneWire`
- `DallasTemperature`
- `MFRC522`
- `SevSeg`

## Libraries By Chapter

### Ch01_Basics
- No extra libraries

### Ch02_Digital_Input_Output
- `LiquidCrystal`

### Ch03_PWM
- `Servo`

### Ch04_ADC
- `Servo`
- `LiquidCrystal`
- `SevSeg`

### Ch05_Interrupts
- `Servo`

### Ch06_UART and Ch06_UART_Serial
- `SoftwareSerial`
- `LiquidCrystal`

### Ch07_SPI
- `SPI`
- `SD`
- `MFRC522`

### Ch08_I2C
- `Wire`
- `LiquidCrystal_I2C`
- `RTClib`
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `Adafruit BMP280 Library`

### Ch09_OneWire
- `OneWire`
- `DallasTemperature`
- `LiquidCrystal`
- `Adafruit GFX Library`
- `Adafruit SSD1306`

## Classroom Advice
- Install all external libraries before the first hardware lab.
- Keep one known-good Uno cable and one known-good Uno board for troubleshooting.
- Test at least one sketch from each main family before class:
- Digital I/O
- PWM
- ADC
- Interrupts
- UART
- SPI
- I2C
- OneWire
