secret = 7

while True:
    text = input("Guess number 0..9: ")
    if text == str(secret):
        print("Correct")
    else:
        print("Try again")
