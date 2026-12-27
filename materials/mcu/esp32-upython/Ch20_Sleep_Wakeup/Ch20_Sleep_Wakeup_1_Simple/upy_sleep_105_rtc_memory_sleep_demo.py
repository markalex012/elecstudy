from machine import RTC
from time import sleep

rtc = RTC()
rtc.memory(b"sleep-demo")

while True:
    print("RTC memory:", rtc.memory())
    sleep(2)
