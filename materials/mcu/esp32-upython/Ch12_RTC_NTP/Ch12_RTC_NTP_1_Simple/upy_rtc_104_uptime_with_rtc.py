from machine import RTC
from time import ticks_ms, ticks_diff, sleep

rtc = RTC()
start = ticks_ms()

while True:
    uptime_ms = ticks_diff(ticks_ms(), start)
    print("RTC:", rtc.datetime(), "Uptime ms:", uptime_ms)
    sleep(1)
