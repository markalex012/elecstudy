from machine import Pin
from time import sleep
pir = Pin(13, Pin.IN)
led = Pin(2, Pin.OUT)
while True:
    led.value(pir.value())
    sleep(0.1)
