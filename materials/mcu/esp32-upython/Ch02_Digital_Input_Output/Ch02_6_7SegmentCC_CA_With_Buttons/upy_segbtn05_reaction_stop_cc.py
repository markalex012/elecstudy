from machine import Pin
from time import sleep_ms
from seg7_helper import SevenSegment

display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="cc")
stop_button = Pin(32, Pin.IN, Pin.PULL_UP)
digit = 0
running = True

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
    if running:
        sleep_ms(180)
        digit = (digit + 1) % 10
    else:
        sleep_ms(50)
    if pressed(stop_button):
        running = not running
