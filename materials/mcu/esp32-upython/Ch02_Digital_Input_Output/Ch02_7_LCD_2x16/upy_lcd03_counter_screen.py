from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
count = 0

while True:
    lcd.put_line(0, "Counter demo")
    lcd.put_line(1, "Value: {:5d}".format(count))
    count += 1
    sleep_ms(500)
