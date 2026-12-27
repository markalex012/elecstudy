import uasyncio as asyncio

async def counter():
    value = 0
    while True:
        print("Counter:", value)
        value += 1
        await asyncio.sleep(1)

asyncio.run(counter())
