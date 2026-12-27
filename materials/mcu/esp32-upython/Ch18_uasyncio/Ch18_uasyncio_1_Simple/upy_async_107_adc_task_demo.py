import uasyncio as asyncio
from machine import ADC, Pin

adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)

async def read_adc():
    while True:
        print("ADC:", adc.read())
        await asyncio.sleep(1)

asyncio.run(read_adc())
