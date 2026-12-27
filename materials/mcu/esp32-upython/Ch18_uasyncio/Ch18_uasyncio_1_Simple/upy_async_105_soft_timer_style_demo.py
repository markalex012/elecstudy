import uasyncio as asyncio

async def timer_like():
    while True:
        print("Timer tick")
        await asyncio.sleep_ms(250)

asyncio.run(timer_like())
