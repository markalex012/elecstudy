from machine import RTC
from time import sleep

rtc = RTC()

while True:
    print("RTC datetime:", rtc.datetime())
    sleep(2)
