from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

def peak(buf, n):
    p = 0
    for i in range(0, n, 2):
        value = int.from_bytes(buf[i:i+2], "little", signed=True)
        if abs(value) > p:
            p = abs(value)
    return p

if I2S is None:
    print("I2S not available")
else:
    mic = I2S(0, sck=Pin(14), ws=Pin(15), sd=Pin(32), mode=I2S.RX, bits=16, format=I2S.MONO, rate=16000, ibuf=4000)
    buf = bytearray(256)
    while True:
        n = mic.readinto(buf)
        if n:
            p = peak(buf, n)
            if p > 12000:
                print("Audio event detected:", p)
        sleep(0.2)
