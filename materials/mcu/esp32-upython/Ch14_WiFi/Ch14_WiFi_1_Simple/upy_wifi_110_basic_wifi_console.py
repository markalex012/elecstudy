import network
from time import sleep

wlan = network.WLAN(network.STA_IF)
wlan.active(True)

while True:
    print("WiFi ready for class demo")
    print("Connected:", wlan.isconnected())
    sleep(2)
