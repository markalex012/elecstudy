from machine import Pin
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)
stop_flag = False

def stop_now(pin):
    global stop_flag
    stop_flag = True

button.irq(trigger=Pin.IRQ_FALLING, handler=stop_now)

while True:
    print("RUN" if not stop_flag else "STOP")
    sleep(0.5)
