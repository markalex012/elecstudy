import uasyncio as asyncio
from machine import ADC, Pin

adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)

async def monitor():
    while True:
        print("Async monitor ADC:", adc.read())
        await asyncio.sleep(1)

asyncio.run(monitor())
