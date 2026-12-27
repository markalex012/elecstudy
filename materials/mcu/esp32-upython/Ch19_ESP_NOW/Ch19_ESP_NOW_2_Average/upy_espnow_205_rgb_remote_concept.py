from time import sleep

colors = ["red", "green", "blue", "yellow"]

while True:
    for color in colors:
        print("Send color:", color)
        sleep(2)
