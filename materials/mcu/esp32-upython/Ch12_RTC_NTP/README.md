# Ch12 RTC NTP

## Goal

- real-time clock, local time handling, RTC memory, NTP sync and timed logic

## Typical Pins

- no dedicated pins for the built-in RTC itself
- WiFi chapters often reuse standard board networking with no extra signal pins

## Main Modules

- `machine.RTC`
- `network`
- `ntptime`
- `time`

## What To Connect

- ESP32-WROOM board
- WiFi network for NTP examples
- optional displays for clock projects

## Notes

- this chapter blends local RTC features and network time sync naturally
- a good bridge between pure hardware and IoT lessons
