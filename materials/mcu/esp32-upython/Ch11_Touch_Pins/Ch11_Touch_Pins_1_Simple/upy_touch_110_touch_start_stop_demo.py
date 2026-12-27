from machine import TouchPad, Pin
from time import sleep

touch = TouchPad(Pin(4))
running = False
threshold = 400
pressed = False

while True:
    value = touch.read()
    if value < threshold and not pressed:
        running = not running
        pressed = True
        print("Running:", running)
    if value >= threshold:
        pressed = False
    sleep(0.05)
