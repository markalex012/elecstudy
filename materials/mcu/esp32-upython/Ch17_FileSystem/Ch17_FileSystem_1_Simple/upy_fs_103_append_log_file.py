from time import ticks_ms

with open("log.txt", "a") as f:
    f.write("Tick: {}\n".format(ticks_ms()))

print("Appended to log.txt")
