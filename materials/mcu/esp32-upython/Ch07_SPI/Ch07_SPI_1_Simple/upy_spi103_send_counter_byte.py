from machine import SPI, Pin
from time import sleep
spi = SPI(2, baudrate=1000000, polarity=0, phase=0, sck=Pin(18), mosi=Pin(23), miso=Pin(19))
cs = Pin(5, Pin.OUT)
value = 0
while True:
    cs.off()
    spi.write(bytes([value]))
    cs.on()
    value = (value + 1) % 256
    sleep(0.5)
