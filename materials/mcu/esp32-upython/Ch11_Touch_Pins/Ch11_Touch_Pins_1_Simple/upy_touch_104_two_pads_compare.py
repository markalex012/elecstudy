from machine import TouchPad, Pin
from time import sleep

t1 = TouchPad(Pin(4))
t2 = TouchPad(Pin(15))

while True:
    v1 = t1.read()
    v2 = t2.read()
    print("T1:", v1, "T2:", v2)
    sleep(0.5)
