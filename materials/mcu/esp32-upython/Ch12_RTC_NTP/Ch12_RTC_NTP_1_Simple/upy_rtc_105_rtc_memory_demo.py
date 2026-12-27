from machine import RTC
from time import sleep

rtc = RTC()
rtc.memory(b"Mark_and_Mike")

while True:
    print("RTC memory:", rtc.memory())
    sleep(2)
