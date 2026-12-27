from machine import UART
from time import sleep, ticks_ms, ticks_diff

uart = UART(2, baudrate=9600, tx=17, rx=16)
last = ticks_ms()

while True:
    if uart.any():
        print("RX:", uart.readline())
    if ticks_diff(ticks_ms(), last) > 1000:
        uart.write("HB\r\n")
        last = ticks_ms()
    sleep(0.05)
