from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

FILENAME = "demo.wav"

if I2S is None:
    print("I2S is not available.")
else:
    audio_out = I2S(0, sck=Pin(14), ws=Pin(15), sd=Pin(22), mode=I2S.TX, bits=16, format=I2S.MONO, rate=16000, ibuf=4000)
    try:
        with open(FILENAME, "rb") as f:
            f.read(44)
            while True:
                chunk = f.read(512)
                if not chunk:
                    break
                audio_out.write(chunk)
        print("WAV playback finished")
    except OSError:
        print("Place demo.wav on the board to test playback.")
    while True:
        sleep(2)
