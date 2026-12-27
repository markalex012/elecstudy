from machine import Pin, PWM
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)
servo = PWM(Pin(13), freq=50)
positions = [25, 77, 128]
index = 0

def pressed(pin):
    global index
    index = (index + 1) % len(positions)
    servo.duty(positions[index])

button.irq(trigger=Pin.IRQ_FALLING, handler=pressed)

while True:
    sleep(1)
