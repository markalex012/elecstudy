from machine import Pin
from time import sleep

p1 = Pin(13, Pin.IN, Pin.PULL_UP)
p2 = Pin(14, Pin.IN, Pin.PULL_UP)
winner = 0

def hit1(pin):
    global winner
    if winner == 0:
        winner = 1

def hit2(pin):
    global winner
    if winner == 0:
        winner = 2

p1.irq(trigger=Pin.IRQ_FALLING, handler=hit1)
p2.irq(trigger=Pin.IRQ_FALLING, handler=hit2)

while True:
    if winner:
        print("Winner =", winner)
        sleep(1)
        winner = 0
