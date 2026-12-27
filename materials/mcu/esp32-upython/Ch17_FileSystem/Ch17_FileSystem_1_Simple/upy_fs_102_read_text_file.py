try:
    with open("demo1.txt", "r") as f:
        print(f.read())
except OSError:
    print("File not found")
