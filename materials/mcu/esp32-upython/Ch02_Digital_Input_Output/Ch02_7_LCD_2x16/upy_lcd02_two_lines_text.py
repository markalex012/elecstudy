from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()

while True:
    lcd.put_line(0, "Line 1 ready")
    lcd.put_line(1, "Line 2 ready")
    sleep_ms(800)
