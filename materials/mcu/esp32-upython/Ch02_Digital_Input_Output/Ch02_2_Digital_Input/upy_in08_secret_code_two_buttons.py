from machine import Pin
from time import sleep
b1 = Pin(13, Pin.IN, Pin.PULL_UP)
b2 = Pin(14, Pin.IN, Pin.PULL_UP)
code = [1,2,1]
entered = []
last1 = 1
last2 = 1
while True:
    n1 = b1.value()
    n2 = b2.value()
    if last1 == 1 and n1 == 0:
        entered.append(1)
        print(entered)
        sleep(0.2)
    if last2 == 1 and n2 == 0:
        entered.append(2)
        print(entered)
        sleep(0.2)
    if len(entered) == 3:
        print("OPEN" if entered == code else "WRONG")
        entered = []
    last1 = n1
    last2 = n2
