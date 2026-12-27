from machine import RTC
from time import sleep

rtc = RTC()

while True:
    second = rtc.datetime()[6]
    print("Second:", second)
    sleep(1)
