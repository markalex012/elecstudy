from machine import TouchPad, Pin
from time import sleep

touch = TouchPad(Pin(4))
led = Pin(2, Pin.OUT)
threshold = 400

while True:
    if touch.read() < threshold:
        led.on()
        print("Touched")
    else:
        led.off()
    sleep(0.05)
