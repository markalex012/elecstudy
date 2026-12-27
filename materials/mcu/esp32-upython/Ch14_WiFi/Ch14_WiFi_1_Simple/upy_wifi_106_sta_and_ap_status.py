import network
from time import sleep

sta = network.WLAN(network.STA_IF)
ap = network.WLAN(network.AP_IF)

sta.active(True)
ap.active(True)
ap.config(essid="ESP32_Demo", password="12345678")

while True:
    print("STA active:", sta.active())
    print("AP active:", ap.active())
    print("AP config:", ap.ifconfig())
    sleep(2)
