from machine import UART, PWM, Pin
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
ena = PWM(Pin(23), freq=1000)
in1 = Pin(18, Pin.OUT)
in2 = Pin(19, Pin.OUT)
in1.on(); in2.off()

while True:
    if uart.any():
        line = uart.readline()
        if line:
            try:
                value = int(line.strip())
                value = max(0, min(1023, value))
                ena.duty(value)
                uart.write("MOTOR %d\r\n" % value)
            except:
                uart.write("ERR\r\n")
    sleep(0.05)
