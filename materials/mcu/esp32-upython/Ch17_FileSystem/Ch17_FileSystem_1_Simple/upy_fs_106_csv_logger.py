from time import ticks_ms

with open("data.csv", "a") as f:
    f.write("{},{}\n".format(ticks_ms(), 123))

print("CSV row written")
