from machine import Pin
from time import sleep_ms
from seg7_helper import SevenSegment

display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="cc")
up_button = Pin(32, Pin.IN, Pin.PULL_UP)
down_button = Pin(33, Pin.IN, Pin.PULL_UP)
digit = 0

def pressed(btn):
    if btn.value() == 0:
        sleep_ms(20)
        if btn.value() == 0:
            while btn.value() == 0:
                sleep_ms(10)
            return True
    return False

while True:
    display.show_digit(digit)
    if pressed(up_button):
        digit = (digit + 1) % 10
    if pressed(down_button):
        digit = (digit - 1) % 10
