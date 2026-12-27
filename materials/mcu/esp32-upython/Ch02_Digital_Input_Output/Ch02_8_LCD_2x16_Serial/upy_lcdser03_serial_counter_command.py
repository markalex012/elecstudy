from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
count = 0

while True:
    cmd = input("Type +, -, or 0: ").strip()
    if cmd == "+":
        count += 1
    elif cmd == "-":
        count -= 1
    elif cmd == "0":
        count = 0
    lcd.put_line(0, "Counter cmd")
    lcd.put_line(1, "Value: {:5d}".format(count))
