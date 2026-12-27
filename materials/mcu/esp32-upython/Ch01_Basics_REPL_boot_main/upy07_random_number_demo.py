import urandom
import time

while True:
    print("Random =", urandom.getrandbits(8))
    time.sleep(1)
