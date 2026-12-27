from machine import Pin
from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
button = Pin(32, Pin.IN, Pin.PULL_UP)
index = 0
messages = ["Hello class", "ESP32 ready", "Button pressed"]

def pressed(btn):
    if btn.value() == 0:
        sleep_ms(20)
        if btn.value() == 0:
            while btn.value() == 0:
                sleep_ms(10)
            return True
    return False

while True:
    lcd.put_line(0, "Button message")
    lcd.put_line(1, messages[index])
    if pressed(button):
        index = (index + 1) % len(messages)
    sleep_ms(50)
