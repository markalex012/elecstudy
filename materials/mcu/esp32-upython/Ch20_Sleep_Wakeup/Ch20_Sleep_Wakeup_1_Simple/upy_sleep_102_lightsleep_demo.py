from machine import lightsleep
from time import sleep

print("Entering light sleep for 3 seconds")
sleep(2)
lightsleep(3000)
print("Back from light sleep")
