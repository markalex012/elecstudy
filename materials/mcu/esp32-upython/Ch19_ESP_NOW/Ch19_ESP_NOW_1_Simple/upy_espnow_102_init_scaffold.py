from time import sleep

try:
    import network
    import espnow
except ImportError:
    espnow = None

if espnow is None:
    print("ESP-NOW is not available in this firmware build.")
else:
    sta = network.WLAN(network.STA_IF)
    sta.active(True)
    e = espnow.ESPNow()
    e.active(True)
    while True:
        print("ESP-NOW initialized")
        sleep(2)
