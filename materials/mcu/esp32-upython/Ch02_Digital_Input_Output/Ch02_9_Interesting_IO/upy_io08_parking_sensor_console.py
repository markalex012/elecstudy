from machine import Pin
from time import sleep
sensor = Pin(13, Pin.IN)
while True:
    print("Obstacle" if sensor.value() == 0 else "Clear")
    sleep(0.2)
