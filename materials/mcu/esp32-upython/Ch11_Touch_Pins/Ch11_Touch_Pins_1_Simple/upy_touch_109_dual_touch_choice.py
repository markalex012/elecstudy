from machine import TouchPad, Pin
from time import sleep

left = TouchPad(Pin(4))
right = TouchPad(Pin(15))
threshold = 400

while True:
    l = left.read()
    r = right.read()
    if l < threshold and r >= threshold:
        print("LEFT")
    elif r < threshold and l >= threshold:
        print("RIGHT")
    elif l < threshold and r < threshold:
        print("BOTH")
    sleep(0.1)
