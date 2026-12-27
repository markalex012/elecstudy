import uasyncio as asyncio

async def worker():
    while True:
        print("Worker running")
        await asyncio.sleep(1)

async def main():
    task = asyncio.create_task(worker())
    await asyncio.sleep(3)
    task.cancel()
    print("Task canceled")

asyncio.run(main())
