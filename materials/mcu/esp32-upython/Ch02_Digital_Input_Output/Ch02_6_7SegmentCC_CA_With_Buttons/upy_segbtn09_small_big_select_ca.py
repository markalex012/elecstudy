from machine import Pin
from time import sleep_ms
from seg7_helper import SevenSegment

display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="ca")
mode_button = Pin(32, Pin.IN, Pin.PULL_UP)
group_small = True

def pressed(btn):
    if btn.value() == 0:
        sleep_ms(20)
        if btn.value() == 0:
            while btn.value() == 0:
                sleep_ms(10)
            return True
    return False

while True:
    digits = (0, 1, 2, 3, 4) if group_small else (5, 6, 7, 8, 9)
    for digit in digits:
        display.show_digit(digit)
        for _ in range(10):
            if pressed(mode_button):
                group_small = not group_small
                break
            sleep_ms(40)
