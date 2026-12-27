from machine import Pin
from time import sleep_ms
from seg7_helper import SevenSegment

display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="ca")
next_button = Pin(32, Pin.IN, Pin.PULL_UP)
check_button = Pin(33, Pin.IN, Pin.PULL_UP)
digit = 0
secret = 7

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
    if pressed(next_button):
        digit = (digit + 1) % 10
    if pressed(check_button):
        if digit == secret:
            for _ in range(4):
                display.show_digit(8)
                sleep_ms(150)
                display.clear()
                sleep_ms(150)
        else:
            for _ in range(2):
                display.show_mask(0b01000000)  # segment g only
                sleep_ms(200)
                display.clear()
                sleep_ms(200)
