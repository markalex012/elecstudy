from machine import Pin
from time import sleep
up = Pin(13, Pin.IN, Pin.PULL_UP)
down = Pin(14, Pin.IN, Pin.PULL_UP)
item = 0
last_up = 1
last_down = 1
while True:
    nu = up.value()
    nd = down.value()
    if last_up == 1 and nu == 0:
        item = (item + 1) % 4
        print("Menu =", item)
        sleep(0.2)
    if last_down == 1 and nd == 0:
        item = (item - 1) % 4
        print("Menu =", item)
        sleep(0.2)
    last_up = nu
    last_down = nd
