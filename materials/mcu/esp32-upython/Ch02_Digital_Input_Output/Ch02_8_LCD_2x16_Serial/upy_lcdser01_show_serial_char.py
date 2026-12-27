from lcd_4bit import LCD4Bit

lcd = LCD4Bit()

while True:
    text = input("Type one character: ")
    lcd.put_line(0, "Serial char")
    lcd.put_line(1, (text[:1] if text else " ") + "              ")
