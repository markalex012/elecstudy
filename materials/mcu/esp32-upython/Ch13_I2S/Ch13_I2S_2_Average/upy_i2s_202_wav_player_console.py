from time import sleep

try:
    from machine import I2S, Pin
except ImportError:
    I2S = None

FILENAME = "demo.wav"

if I2S is None:
    print("I2S not available")
else:
    out = I2S(0, sck=Pin(14), ws=Pin(15), sd=Pin(22), mode=I2S.TX, bits=16, format=I2S.MONO, rate=16000, ibuf=4000)
    try:
        with open(FILENAME, "rb") as f:
            header = f.read(44)
            print("WAV header bytes:", len(header))
            while True:
                chunk = f.read(512)
                if not chunk:
                    break
                out.write(chunk)
                print("Wrote chunk:", len(chunk))
        print("Playback complete")
    except OSError:
        print("Copy demo.wav to the board first")
    while True:
        sleep(2)
