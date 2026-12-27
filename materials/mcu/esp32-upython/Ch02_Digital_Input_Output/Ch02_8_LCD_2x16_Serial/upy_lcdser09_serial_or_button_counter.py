from machine import Pin
from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
button = Pin(32, Pin.IN, Pin.PULL_UP)
count = 0

def pressed(btn):
    if btn.value() == 0:
        sleep_ms(20)
        if btn.value() == 0:
            while btn.value() == 0:
                sleep_ms(10)
            return True
    return False

while True:
    lcd.put_line(0, "Counter mode")
    lcd.put_line(1, "Value: {:5d}".format(count))
    if pressed(button):
        count += 1
    command = input("Type + or Enter: ").strip()
    if command == "+":
        count += 1
