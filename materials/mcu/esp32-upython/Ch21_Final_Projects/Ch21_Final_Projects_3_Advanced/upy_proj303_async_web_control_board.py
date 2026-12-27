import uasyncio as asyncio
from machine import Pin

led = Pin(2, Pin.OUT)

async def blink():
    while True:
        led.value(not led.value())
        await asyncio.sleep(1)

asyncio.run(blink())
