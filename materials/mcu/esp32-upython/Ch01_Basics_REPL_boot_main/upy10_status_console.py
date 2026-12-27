from machine import unique_id
import ubinascii
import os
import time

while True:
    print("Board ID =", ubinascii.hexlify(unique_id()).decode())
    print("Files =", os.listdir())
    print("Status OK")
    print("----------------")
    time.sleep(2)
