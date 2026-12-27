from time import sleep
import math

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

def tone_buffer(samples=200, amplitude=16000):
    data = bytearray()
    for i in range(samples):
        angle = 2 * math.pi * i / samples
        value = int(amplitude * math.sin(angle))
        data += value.to_bytes(2, "little", signed=True)
    return data

if I2S is None:
    print("I2S not available")
else:
    out = I2S(0, sck=Pin(14), ws=Pin(15), sd=Pin(22), mode=I2S.TX, bits=16, format=I2S.MONO, rate=16000, ibuf=4000)
    buf = tone_buffer()
    while True:
        out.write(buf)
        print("Tone buffer written")
        sleep(1)
