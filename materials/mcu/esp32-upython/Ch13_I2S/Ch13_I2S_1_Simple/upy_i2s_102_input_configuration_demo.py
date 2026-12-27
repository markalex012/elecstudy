from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

if I2S is None:
    print("I2S is not available in this MicroPython build.")
else:
    mic = I2S(
        0,
        sck=Pin(14),
        ws=Pin(15),
        sd=Pin(32),
        mode=I2S.RX,
        bits=16,
        format=I2S.MONO,
        rate=16000,
        ibuf=4000
    )
    print("I2S RX configured on GPIO14/GPIO15/GPIO32")
    while True:
        print("I2S input ready")
        sleep(2)
