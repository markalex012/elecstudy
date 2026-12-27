from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

def level_from_buffer(buf, n):
    peak = 0
    for i in range(0, n, 2):
        value = int.from_bytes(buf[i:i+2], "little", signed=True)
        if abs(value) > peak:
            peak = abs(value)
    return peak

def bar(level):
    count = min(level // 2000, 16)
    return "#" * count

if I2S is None:
    print("I2S not available")
else:
    mic = I2S(0, sck=Pin(14), ws=Pin(15), sd=Pin(32), mode=I2S.RX, bits=16, format=I2S.MONO, rate=16000, ibuf=4000)
    buf = bytearray(256)
    while True:
        n = mic.readinto(buf)
        if n:
            level = level_from_buffer(buf, n)
            print(bar(level), level)
        sleep(0.5)
