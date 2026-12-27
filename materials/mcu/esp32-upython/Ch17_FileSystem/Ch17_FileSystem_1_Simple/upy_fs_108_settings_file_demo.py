settings = "brightness=128\nmode=auto\n"

with open("settings.txt", "w") as f:
    f.write(settings)

with open("settings.txt", "r") as f:
    print(f.read())
