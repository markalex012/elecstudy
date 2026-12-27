from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
items = ["1. LEDs", "2. Buttons", "3. ADC", "4. PWM"]

while True:
    for item in items:
        lcd.put_line(0, "Simple menu")
        lcd.put_line(1, item)
        sleep_ms(800)
