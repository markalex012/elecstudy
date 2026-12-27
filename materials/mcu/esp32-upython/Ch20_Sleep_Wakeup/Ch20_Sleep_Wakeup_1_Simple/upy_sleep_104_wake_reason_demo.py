from machine import wake_reason
from time import sleep

while True:
    print("Wake reason:", wake_reason())
    sleep(2)
