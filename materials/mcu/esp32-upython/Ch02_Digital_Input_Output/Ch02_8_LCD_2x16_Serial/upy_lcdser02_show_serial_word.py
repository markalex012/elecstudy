from lcd_4bit import LCD4Bit

lcd = LCD4Bit()

while True:
    text = input("Type one word: ")
    lcd.put_line(0, "Serial word")
    lcd.put_line(1, text[:16])
