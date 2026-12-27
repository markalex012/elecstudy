from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

if I2S is None:
    print("I2S is not available in this MicroPython build.")
else:
    audio_out = I2S(
        0,
        sck=Pin(14),
        ws=Pin(15),
        sd=Pin(22),
        mode=I2S.TX,
        bits=16,
        format=I2S.MONO,
        rate=16000,
        ibuf=2000
    )
    print("I2S TX configured on GPIO14/GPIO15/GPIO22")
    while True:
        print("I2S output ready")
        sleep(2)
