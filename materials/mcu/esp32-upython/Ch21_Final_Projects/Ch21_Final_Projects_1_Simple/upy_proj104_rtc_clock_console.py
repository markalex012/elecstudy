from machine import RTC
from time import sleep

rtc = RTC()

while True:
    print("Clock project:", rtc.datetime())
    sleep(1)
