from machine import UART, PWM, Pin
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
led = PWM(Pin(2), freq=1000)

while True:
    if uart.any():
        line = uart.readline()
        if line:
            try:
                value = int(line.strip())
                value = max(0, min(1023, value))
                led.duty(value)
                uart.write("PWM %d\r\n" % value)
            except:
                uart.write("ERR\r\n")
    sleep(0.05)
