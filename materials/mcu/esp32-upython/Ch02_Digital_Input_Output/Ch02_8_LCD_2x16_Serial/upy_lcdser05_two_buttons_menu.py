from machine import Pin
from time import sleep_ms
from lcd_4bit import LCD4Bit

lcd = LCD4Bit()
next_button = Pin(32, Pin.IN, Pin.PULL_UP)
select_button = Pin(33, Pin.IN, Pin.PULL_UP)
items = ["LED demo", "ADC demo", "PWM demo", "UART demo"]
index = 0

def pressed(btn):
    if btn.value() == 0:
        sleep_ms(20)
        if btn.value() == 0:
            while btn.value() == 0:
                sleep_ms(10)
            return True
    return False

while True:
    lcd.put_line(0, "Menu")
    lcd.put_line(1, items[index])
    if pressed(next_button):
        index = (index + 1) % len(items)
    if pressed(select_button):
        lcd.put_line(0, "Selected")
        lcd.put_line(1, items[index])
        sleep_ms(700)
