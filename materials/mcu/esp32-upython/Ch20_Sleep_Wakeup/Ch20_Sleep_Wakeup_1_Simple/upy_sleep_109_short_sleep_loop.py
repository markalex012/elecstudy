from machine import lightsleep
from time import sleep

while True:
    print("Sleep 1 second")
    lightsleep(1000)
    print("Awake again")
    sleep(1)
