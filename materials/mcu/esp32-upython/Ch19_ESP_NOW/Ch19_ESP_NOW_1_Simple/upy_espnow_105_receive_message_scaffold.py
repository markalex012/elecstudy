from time import sleep

try:
    import network
    import espnow
except ImportError:
    espnow = None

if espnow is None:
    print("ESP-NOW not available.")
else:
    sta = network.WLAN(network.STA_IF)
    sta.active(True)
    e = espnow.ESPNow()
    e.active(True)
    while True:
        host, msg = e.recv()
        if msg:
            print("From:", host, "Message:", msg)
        sleep(1)
