from machine import Pin
from time import sleep
sensor = Pin(13, Pin.IN)
lamp = Pin(2, Pin.OUT)
while True:
    lamp.value(sensor.value())
    sleep(0.1)
