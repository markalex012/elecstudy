from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

def build_square_buffer(samples=200):
    data = bytearray()
    for i in range(samples):
        value = 30000 if i < samples // 2 else -30000
        data += int(value).to_bytes(2, "little", signed=True)
    return data

if I2S is None:
    print("I2S is not available.")
else:
    audio_out = I2S(0, sck=Pin(14), ws=Pin(15), sd=Pin(22), mode=I2S.TX, bits=16, format=I2S.MONO, rate=16000, ibuf=4000)
    buffer = build_square_buffer()
    while True:
        audio_out.write(buffer)
        print("Played square-wave buffer")
        sleep(1)
