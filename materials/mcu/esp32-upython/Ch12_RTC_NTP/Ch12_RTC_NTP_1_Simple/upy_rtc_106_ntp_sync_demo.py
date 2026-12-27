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
    print("Connecting to WiFi...")
    sleep(1)

print("WiFi connected:", wlan.ifconfig())
ntptime.settime()

rtc = RTC()
print("RTC after NTP:", rtc.datetime())
