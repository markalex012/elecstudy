from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

if I2S is None:
    print("I2S not available")
else:
    mic = I2S(0, sck=Pin(14), ws=Pin(15), sd=Pin(32), mode=I2S.RX, bits=16, format=I2S.MONO, rate=16000, ibuf=4000)
    buf = bytearray(256)
    while True:
        n = mic.readinto(buf)
        print("Audio monitor bytes:", n)
        sleep(1)
