from machine import UART, PWM, Pin
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
servo = PWM(Pin(13), freq=50)

while True:
    if uart.any():
        line = uart.readline()
        if line:
            try:
                angle = int(line.strip())
                angle = max(0, min(180, angle))
                duty = 25 + (angle * 103) // 180
                servo.duty(duty)
                uart.write("ANGLE %d\r\n" % angle)
            except:
                uart.write("ERR\r\n")
    sleep(0.05)
