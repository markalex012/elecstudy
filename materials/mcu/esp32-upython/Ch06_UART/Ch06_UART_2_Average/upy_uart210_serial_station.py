from machine import UART, Pin
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
led = Pin(2, Pin.OUT)
count = 0

while True:
    if uart.any():
        data = uart.read(1)
        if data == b't':
            led.value(not led.value())
        elif data == b'r':
            count = 0
        uart.write("COUNT %d\r\n" % count)
    count += 1
    sleep(0.2)
