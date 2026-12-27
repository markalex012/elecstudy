from machine import Pin
from time import sleep
relay = Pin(26, Pin.OUT)
while True:
    relay.on()
    sleep(1)
    relay.off()
    sleep(1)
