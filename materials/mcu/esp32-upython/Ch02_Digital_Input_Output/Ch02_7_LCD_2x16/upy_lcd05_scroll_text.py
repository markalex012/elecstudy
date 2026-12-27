from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
message = "MicroPython on ESP32 is fun   "

while True:
    for start in range(len(message) - 15):
        lcd.put_line(0, "Scrolling text")
        lcd.put_line(1, message[start:start + 16])
        sleep_ms(250)
