from machine import TouchPad, Pin
from time import sleep

touch = TouchPad(Pin(4))
threshold = 400
count = 0
pressed = False

while True:
    value = touch.read()
    if value < threshold and not pressed:
        count += 1
        pressed = True
        print("Touch count:", count)
    if value >= threshold:
        pressed = False
    sleep(0.05)
