import uasyncio as asyncio

async def producer():
    value = 0
    while True:
        print("Produce", value)
        value += 1
        await asyncio.sleep(1)

async def consumer():
    while True:
        print("Consume latest value")
        await asyncio.sleep(1.5)

async def main():
    asyncio.create_task(producer())
    asyncio.create_task(consumer())
    while True:
        await asyncio.sleep(5)

asyncio.run(main())
