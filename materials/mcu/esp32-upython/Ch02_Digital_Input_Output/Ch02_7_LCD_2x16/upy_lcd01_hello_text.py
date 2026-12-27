from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()

while True:
    lcd.put_line(0, "Hello, Mark!")
    lcd.put_line(1, "ESP32 uPython")
    sleep_ms(800)
