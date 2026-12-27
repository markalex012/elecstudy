from machine import Pin
from time import sleep
in1 = Pin(18, Pin.OUT)
in2 = Pin(19, Pin.OUT)
while True:
    in1.on(); in2.off(); sleep(2)
    in1.off(); in2.on(); sleep(2)
