from machine import Pin
from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
button = Pin(32, Pin.IN, Pin.PULL_UP)
name = "Student"

def pressed(btn):
    if btn.value() == 0:
        sleep_ms(20)
        if btn.value() == 0:
            while btn.value() == 0:
                sleep_ms(10)
            return True
    return False

while True:
    text = input("Type a name: ").strip()
    if text:
        name = text
    lcd.put_line(0, "Saved name")
    lcd.put_line(1, name[:16])
    while not pressed(button):
        sleep_ms(30)
    lcd.put_line(0, "Button show")
    lcd.put_line(1, name[:16])
