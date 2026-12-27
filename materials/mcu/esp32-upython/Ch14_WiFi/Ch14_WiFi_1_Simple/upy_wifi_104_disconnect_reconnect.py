import network
from time import sleep

SSID = "YOUR_WIFI_NAME"
PASSWORD = "YOUR_WIFI_PASSWORD"

wlan = network.WLAN(network.STA_IF)
wlan.active(True)
wlan.connect(SSID, PASSWORD)

while not wlan.isconnected():
    print("Connecting...")
    sleep(1)

print("Connected")
sleep(3)
wlan.disconnect()
print("Disconnected")
sleep(2)
wlan.connect(SSID, PASSWORD)

while not wlan.isconnected():
    print("Reconnecting...")
    sleep(1)

print("Connected again:", wlan.ifconfig())
