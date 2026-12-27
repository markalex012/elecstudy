from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

if I2S is None:
    print("I2S is not available.")
else:
    audio_out = I2S(0, sck=Pin(14), ws=Pin(15), sd=Pin(22), mode=I2S.TX, bits=16, format=I2S.MONO, rate=16000, ibuf=2000)
    silence = bytearray(400)
    while True:
        audio_out.write(silence)
        print("Wrote silence buffer")
        sleep(1)
