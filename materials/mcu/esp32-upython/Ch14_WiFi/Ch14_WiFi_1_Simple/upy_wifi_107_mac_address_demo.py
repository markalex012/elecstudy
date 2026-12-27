import network
from ubinascii import hexlify
from time import sleep

wlan = network.WLAN(network.STA_IF)
wlan.active(True)

while True:
    mac = hexlify(wlan.config("mac"), ":").decode()
    print("MAC:", mac)
    sleep(3)
