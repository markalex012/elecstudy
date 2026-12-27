from machine import RTC
from time import sleep

rtc = RTC()

while True:
    print("RTC status console")
    print("Datetime:", rtc.datetime())
    print("Memory:", rtc.memory())
    sleep(2)
