from machine import reset_cause, wake_reason
from time import sleep

while True:
    print("Reset cause:", reset_cause())
    print("Wake reason:", wake_reason())
    sleep(2)
