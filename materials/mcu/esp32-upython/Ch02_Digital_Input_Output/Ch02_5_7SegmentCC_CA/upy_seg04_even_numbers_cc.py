from time import sleep_ms
from seg7_helper import SevenSegment

display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="cc")

while True:
    for digit in (0, 2, 4, 6, 8):
        display.show_digit(digit)
        sleep_ms(600)
