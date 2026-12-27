from machine import Pin


class SevenSegment:
    DIGITS = (
        0b00111111,  # 0
        0b00000110,  # 1
        0b01011011,  # 2
        0b01001111,  # 3
        0b01100110,  # 4
        0b01101101,  # 5
        0b01111101,  # 6
        0b00000111,  # 7
        0b01111111,  # 8
        0b01101111,  # 9
    )

    def __init__(self, pins, common="cc"):
        self.common = common.lower()
        self.active_high = self.common == "cc"
        self.pins = [Pin(pin, Pin.OUT) for pin in pins]
        self.clear()

    def _write(self, index, on):
        value = 1 if on else 0
        if not self.active_high:
            value = 0 if on else 1
        self.pins[index].value(value)

    def clear(self):
        for index in range(8):
            self._write(index, False)

    def show_mask(self, mask):
        for index in range(8):
            self._write(index, (mask >> index) & 1)

    def show_digit(self, digit, decimal_point=False):
        mask = self.DIGITS[digit % 10]
        if decimal_point:
            mask |= 0b10000000
        self.show_mask(mask)
