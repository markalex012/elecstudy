from time import ticks_ms, sleep

while True:
    with open("project_log.txt", "a") as f:
        f.write("tick={}\n".format(ticks_ms()))
    print("Logged one line")
    sleep(2)
