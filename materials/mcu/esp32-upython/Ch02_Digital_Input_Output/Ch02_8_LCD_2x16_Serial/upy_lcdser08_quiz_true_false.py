from lcd_4bit import LCD4Bit

lcd = LCD4Bit()

while True:
    lcd.put_line(0, "2+2=4 ? y/n")
    answer = input("Type y or n: ").strip().lower()
    if answer == "y":
        lcd.put_line(0, "Correct!")
        lcd.put_line(1, "Well done")
    else:
        lcd.put_line(0, "Wrong answer")
        lcd.put_line(1, "Try again")
