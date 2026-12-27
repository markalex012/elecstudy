import network
from time import sleep

ap = network.WLAN(network.AP_IF)
ap.active(True)
ap.config(essid="ESP32_Mark_Mike", password="12345678")

while True:
    print("AP active:", ap.ifconfig())
    sleep(2)
