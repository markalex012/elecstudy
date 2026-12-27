from machine import RTC
from time import sleep

rtc = RTC()
target_hour = 7
target_minute = 30

while True:
    year, month, day, weekday, hour, minute, second, subsecond = rtc.datetime()
    print("Current time:", hour, minute, second)
    if hour == target_hour and minute == target_minute:
        print("ALARM TIME")
    sleep(1)
