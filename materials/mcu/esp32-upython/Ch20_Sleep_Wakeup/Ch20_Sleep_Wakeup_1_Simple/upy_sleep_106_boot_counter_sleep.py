filename = "sleep_count.txt"

try:
    with open(filename, "r") as f:
        count = int(f.read())
except:
    count = 0

count += 1

with open(filename, "w") as f:
    f.write(str(count))

print("Boot count:", count)
