from machine import Pin
from time import sleep

led = Pin(2, Pin.OUT)

print("Project idea: WiFi LED dashboard")
print("Step 1: blink local LED")
print("Step 2: add WiFi")
print("Step 3: add a small web page")

while True:
    led.value(not led.value())
    sleep(1)
