from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
screens = [
    ("A robot wakes", "inside a lab"),
    ("He sees light", "and says hello"),
    ("Mission start", "learn coding!"),
]

while True:
    for top, bottom in screens:
        lcd.put_line(0, top)
        lcd.put_line(1, bottom)
        sleep_ms(1200)
