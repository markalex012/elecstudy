import uasyncio as asyncio
from machine import Pin

led = Pin(2, Pin.OUT)

async def blink():
    while True:
        led.value(not led.value())
        await asyncio.sleep(0.5)

async def printer():
    while True:
        print("ESP32 is alive")
        await asyncio.sleep(2)

async def main():
    asyncio.create_task(blink())
    asyncio.create_task(printer())
    while True:
        await asyncio.sleep(5)

asyncio.run(main())
