from machine import RTC
from time import sleep
import network
import ntptime

SSID = "YOUR_WIFI_NAME"
PASSWORD = "YOUR_WIFI_PASSWORD"

wlan = network.WLAN(network.STA_IF)
wlan.active(True)
wlan.connect(SSID, PASSWORD)

while not wlan.isconnected():
    print("Connecting...")
    sleep(1)

ntptime.settime()
rtc = RTC()

while True:
    print("Synced RTC:", rtc.datetime())
    sleep(2)
