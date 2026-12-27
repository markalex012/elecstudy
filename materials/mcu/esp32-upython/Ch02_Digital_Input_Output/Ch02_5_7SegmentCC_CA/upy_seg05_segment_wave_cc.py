from time import sleep_ms
from seg7_helper import SevenSegment

display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="cc")
segments = [1 << i for i in range(8)]

while True:
    for mask in segments:
        display.show_mask(mask)
        sleep_ms(150)
