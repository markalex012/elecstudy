from machine import SPI, Pin
from time import sleep
spi = SPI(2, baudrate=1000000, polarity=0, phase=0, sck=Pin(18), mosi=Pin(23), miso=Pin(19))
cs = Pin(5, Pin.OUT)
while True:
    cs.off()
    spi.write(b'HELLO')
    cs.on()
    sleep(1)
