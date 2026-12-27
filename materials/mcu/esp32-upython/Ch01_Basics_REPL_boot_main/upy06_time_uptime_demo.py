import time

start = time.ticks_ms()

while True:
    now = time.ticks_ms()
    print("Uptime ms =", time.ticks_diff(now, start))
    time.sleep(1)
