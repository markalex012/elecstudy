from machine import TouchPad, Pin
from time import sleep

touch = TouchPad(Pin(4))
threshold = 400

while True:
    if touch.read() < threshold:
        print("Touch BLE lock: unlock request")
    sleep(0.1)
