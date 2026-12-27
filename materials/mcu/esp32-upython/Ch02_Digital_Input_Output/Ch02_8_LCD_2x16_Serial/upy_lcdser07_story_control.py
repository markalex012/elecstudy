from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
story = {
    "a": ("Robot wakes", "Morning mode"),
    "b": ("Robot walks", "School lab"),
    "c": ("Robot learns", "Python code"),
}

while True:
    cmd = input("Type a, b, or c: ").strip().lower()
    top, bottom = story.get(cmd, ("Unknown cmd", "Try again"))
    lcd.put_line(0, top)
    lcd.put_line(1, bottom)
