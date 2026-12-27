from machine import reset_cause
from time import sleep

while True:
    print("Reset cause:", reset_cause())
    sleep(2)
