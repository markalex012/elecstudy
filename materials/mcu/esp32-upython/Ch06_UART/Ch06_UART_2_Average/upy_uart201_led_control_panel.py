from machine import UART, Pin
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
led = Pin(2, Pin.OUT)

while True:
    if uart.any():
        data = uart.read(1)
        if data == b'1':
            led.on()
            uart.write("LED ON\r\n")
        elif data == b'0':
            led.off()
            uart.write("LED OFF\r\n")
    sleep(0.05)
