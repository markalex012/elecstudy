from time import sleep_ms
from seg7_helper import SevenSegment

display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="ca")

while True:
    display.show_digit(0)
    sleep_ms(500)
