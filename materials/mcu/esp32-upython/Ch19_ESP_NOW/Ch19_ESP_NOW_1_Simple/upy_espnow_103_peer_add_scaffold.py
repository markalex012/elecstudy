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
    try:
        e.add_peer(PEER)
        print("Peer added:", PEER)
    except Exception as err:
        print("Add peer error:", err)
    while True:
        sleep(2)
