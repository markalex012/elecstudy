from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
word = "ESP32"
position = 0
direction = 1

while True:
    line = " " * position + word
    lcd.put_line(0, "Bouncing word")
    lcd.put_line(1, line[:16])
    position += direction
    if position <= 0 or position >= 11:
        direction *= -1
    sleep_ms(180)
