from machine import Pin
from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
button = Pin(32, Pin.IN, Pin.PULL_UP)

def pressed(btn):
    if btn.value() == 0:
        sleep_ms(20)
        if btn.value() == 0:
            while btn.value() == 0:
                sleep_ms(10)
            return True
    return False

while True:
    lcd.put_line(0, "Type: start")
    lcd.put_line(1, "then press btn")
    cmd = input("Command: ").strip().lower()
    if cmd == "start":
        lcd.put_line(0, "Wait...")
        lcd.put_line(1, "Get ready")
        sleep_ms(1200)
        lcd.put_line(0, "PRESS NOW!")
        lcd.put_line(1, "Fast!")
        while not pressed(button):
            sleep_ms(10)
        lcd.put_line(0, "Great job!")
        lcd.put_line(1, "You reacted")
