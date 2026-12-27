from machine import Pin
from time import sleep_ms
from seg7_helper import SevenSegment

display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="cc")
mode_button = Pin(32, Pin.IN, Pin.PULL_UP)
mode_even = True

def pressed(btn):
    if btn.value() == 0:
        sleep_ms(20)
        if btn.value() == 0:
            while btn.value() == 0:
                sleep_ms(10)
            return True
    return False

while True:
    sequence = (0, 2, 4, 6, 8) if mode_even else (1, 3, 5, 7, 9)
    for digit in sequence:
        display.show_digit(digit)
        for _ in range(10):
            if pressed(mode_button):
                mode_even = not mode_even
                break
            sleep_ms(30)
