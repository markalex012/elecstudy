from time import sleep_ms
from seg7_helper import SevenSegment

# a,b,c,d,e,f,g,dp -> GPIO 23,22,21,19,18,5,17,16
display = SevenSegment((23, 22, 21, 19, 18, 5, 17, 16), common="cc")

while True:
    display.show_digit(0)
    sleep_ms(500)
