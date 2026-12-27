import uasyncio as asyncio
from machine import Pin

button = Pin(18, Pin.IN, Pin.PULL_UP)

async def poll_button():
    while True:
        print("Button:", button.value())
        await asyncio.sleep_ms(100)

asyncio.run(poll_button())
