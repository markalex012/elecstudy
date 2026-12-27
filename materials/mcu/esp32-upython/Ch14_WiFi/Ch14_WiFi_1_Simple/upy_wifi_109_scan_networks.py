import network
from time import sleep

wlan = network.WLAN(network.STA_IF)
wlan.active(True)

while True:
    nets = wlan.scan()
    print("Found networks:", len(nets))
    for net in nets[:5]:
        print(net[0].decode(), "RSSI:", net[3])
    sleep(5)
