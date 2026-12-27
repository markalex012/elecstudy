# Ch20 Sleep Wakeup

## Goal

- deep sleep, light sleep, wake reason, reset cause and low-power thinking

## Typical Pins

- LED demos often use `GPIO2`
- wake source hardware may use buttons or touch pins depending on the lesson

## Main Modules

- `machine.deepsleep`
- `machine.lightsleep`
- `machine.reset_cause`
- `machine.wake_reason`
- `machine.RTC`
- `time`

## What To Connect

- optional button wake circuit
- optional touch wake pad
- optional RTC memory or logging support

## Notes

- great chapter for showing why ESP32 is different from simple beginner boards
- board-specific wake behavior should always be tested before class
