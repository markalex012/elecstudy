from machine import deepsleep
from time import sleep

with open("sleep_project_log.txt", "a") as f:
    f.write("node awake\n")

print("Sleep logger node awake")
sleep(2)
deepsleep(5000)
