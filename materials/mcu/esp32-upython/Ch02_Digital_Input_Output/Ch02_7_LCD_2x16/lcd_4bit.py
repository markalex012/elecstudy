from machine import Pin
from time import sleep_ms, sleep_us


class LCD4Bit:
    def __init__(self, rs=23, en=22, d4=21, d5=19, d6=18, d7=5):
        self.rs = Pin(rs, Pin.OUT)
        self.en = Pin(en, Pin.OUT)
        self.data = [Pin(d4, Pin.OUT), Pin(d5, Pin.OUT), Pin(d6, Pin.OUT), Pin(d7, Pin.OUT)]
        self.init()

    def pulse(self):
        self.en.value(0)
        sleep_us(2)
        self.en.value(1)
        sleep_us(2)
        self.en.value(0)
        sleep_us(80)

    def write_nibble(self, nibble):
        for index in range(4):
            self.data[index].value((nibble >> index) & 1)
        self.pulse()

    def send(self, value, is_data):
        self.rs.value(1 if is_data else 0)
        self.write_nibble((value >> 4) & 0x0F)
        self.write_nibble(value & 0x0F)
        sleep_us(80)

    def command(self, value):
        self.send(value, False)
        if value in (0x01, 0x02):
            sleep_ms(2)

    def write_char(self, value):
        self.send(ord(value), True)

    def write_text(self, text):
        for char in text:
            self.write_char(char)

    def init(self):
        sleep_ms(20)
        self.rs.value(0)
        self.en.value(0)
        self.write_nibble(0x03)
        sleep_ms(5)
        self.write_nibble(0x03)
        sleep_ms(1)
        self.write_nibble(0x03)
        self.write_nibble(0x02)
        self.command(0x28)
        self.command(0x0C)
        self.command(0x06)
        self.clear()

    def clear(self):
        self.command(0x01)

    def home(self):
        self.command(0x02)

    def move_to(self, row, col):
        addresses = (0x00, 0x40)
        self.command(0x80 | (addresses[row] + col))

    def put_line(self, row, text):
        self.move_to(row, 0)
        padded = (text + " " * 16)[:16]
        self.write_text(padded)
