from machine import Pin
from time import sleep, ticks_ms, ticks_diff
button = Pin(13, Pin.IN, Pin.PULL_UP)
led = Pin(2, Pin.OUT)
while True:
    print("Wait...")
    sleep(2)
    led.on()
    start = ticks_ms()
    while button.value() == 1:
        pass
    print("Reaction =", ticks_diff(ticks_ms(), start), "ms")
    led.off()
    sleep(1)
