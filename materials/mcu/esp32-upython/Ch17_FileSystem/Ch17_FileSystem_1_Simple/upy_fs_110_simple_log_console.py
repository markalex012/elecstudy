from time import ticks_ms

with open("console_log.txt", "a") as f:
    f.write("Boot at {}\n".format(ticks_ms()))

print("Simple log updated")
