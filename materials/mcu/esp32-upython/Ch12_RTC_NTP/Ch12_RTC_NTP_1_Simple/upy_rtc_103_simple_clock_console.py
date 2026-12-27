from machine import RTC
from time import sleep

rtc = RTC()

while True:
    year, month, day, weekday, hour, minute, second, subsecond = rtc.datetime()
    print("{:02d}/{:02d}/{} {:02d}:{:02d}:{:02d}".format(day, month, year, hour, minute, second))
    sleep(1)
