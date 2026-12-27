from machine import TouchPad, Pin
from time import sleep

touch = TouchPad(Pin(4))
led = Pin(2, Pin.OUT)
threshold = 400

while True:
    value = touch.read()
    led.value(value < threshold)
    print("Touch:", value)
    sleep(0.1)
