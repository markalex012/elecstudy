import uasyncio as asyncio

async def status():
    while True:
        print("uasyncio ready")
        await asyncio.sleep(2)

asyncio.run(status())
