from machine import TouchPad, Pin
from time import sleep

touch = TouchPad(Pin(4))
threshold = 400

while True:
    value = touch.read()
    print("Value:", value)
    if value < threshold:
        print("TOUCHED")
    sleep(0.5)
