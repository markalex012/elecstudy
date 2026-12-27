from machine import ADC, Pin
from time import sleep
a = ADC(Pin(34)); a.atten(ADC.ATTN_11DB)
b = ADC(Pin(35)); b.atten(ADC.ATTN_11DB)
while True:
    va = a.read()
    vb = b.read()
    print("A>B" if va > vb else "B>=A")
    sleep(0.2)
