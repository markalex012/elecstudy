from machine import Pin
from time import sleep

led = Pin(2, Pin.OUT)
state = 0

while True:
    state ^= 1
    led.value(state)
    print("Receiver LED state:", state)
    print("Pair this with ESP-NOW ON/OFF messages")
    sleep(2)
