from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

if I2S is None:
    print("I2S not available")
else:
    mic = I2S(0, sck=Pin(14), ws=Pin(15), sd=Pin(32), mode=I2S.RX, bits=16, format=I2S.MONO, rate=16000, ibuf=4000)
    buf = bytearray(512)
    with open("audio_log.raw", "wb") as f:
        for _ in range(30):
            n = mic.readinto(buf)
            if n:
                f.write(memoryview(buf)[:n])
                print("Logged bytes:", n)
                sleep(0.1)
    print("audio_log.raw written")
