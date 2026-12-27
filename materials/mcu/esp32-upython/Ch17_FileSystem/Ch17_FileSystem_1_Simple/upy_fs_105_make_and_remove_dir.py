import os

dirname = "demo_folder"

try:
    os.mkdir(dirname)
    print("Folder created")
except OSError:
    print("Folder already exists")
