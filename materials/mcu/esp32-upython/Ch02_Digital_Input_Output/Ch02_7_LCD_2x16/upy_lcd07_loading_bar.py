from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()

while True:
    lcd.put_line(0, "Loading...")
    for filled in range(17):
        bar = "#" * filled + "-" * (16 - filled)
        lcd.put_line(1, bar)
        sleep_ms(180)
