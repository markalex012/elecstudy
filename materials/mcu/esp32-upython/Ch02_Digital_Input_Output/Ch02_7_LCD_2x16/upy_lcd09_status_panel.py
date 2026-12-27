from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
mode = 0

while True:
    lcd.put_line(0, "Status panel")
    if mode == 0:
        lcd.put_line(1, "LED OK  TEMP OK")
    elif mode == 1:
        lcd.put_line(1, "WiFi OFF DEMO  ")
    else:
        lcd.put_line(1, "READY FOR LAB  ")
    mode = (mode + 1) % 3
    sleep_ms(900)
