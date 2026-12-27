from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
seconds = 0

while True:
    minutes = seconds // 60
    remain = seconds % 60
    lcd.put_line(0, "Simple clock")
    lcd.put_line(1, "{:02d}:{:02d}".format(minutes, remain))
    seconds += 1
    sleep_ms(1000)
