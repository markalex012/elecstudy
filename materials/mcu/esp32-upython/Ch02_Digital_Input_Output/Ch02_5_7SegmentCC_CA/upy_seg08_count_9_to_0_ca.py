from time import sleep_ms
from seg7_helper import SevenSegment

display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="ca")

while True:
    for digit in range(9, -1, -1):
        display.show_digit(digit)
        sleep_ms(500)
