from machine import Pin, deepsleep
from time import sleep

led = Pin(2, Pin.OUT)
led.on()
print("LED on before sleep")
sleep(2)
led.off()
deepsleep(4000)
