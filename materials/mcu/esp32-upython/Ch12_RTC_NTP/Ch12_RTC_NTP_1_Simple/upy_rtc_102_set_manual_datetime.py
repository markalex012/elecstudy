from machine import RTC
from time import sleep

rtc = RTC()
rtc.datetime((2026, 4, 3, 4, 12, 0, 0, 0))

while True:
    print("Manual RTC datetime:", rtc.datetime())
    sleep(2)
