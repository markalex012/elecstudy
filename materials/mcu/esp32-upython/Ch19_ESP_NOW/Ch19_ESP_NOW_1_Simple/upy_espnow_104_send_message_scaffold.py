from time import sleep

PEER = b"\xaa\xbb\xcc\xdd\xee\xff"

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
    e.add_peer(PEER)
    counter = 0
    while True:
        msg = "hello {}".format(counter)
        e.send(PEER, msg)
        print("Sent:", msg)
        counter += 1
        sleep(2)
