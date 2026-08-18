# PaperWake

PaperWake is a simple, yet functional E-ink alarm clock. No apps, no subscriptions, just a clock that wakes you up without distractions.

## Features

- **5.79" E-ink screen** - Pleasant for the eyes.
- **Physical controls** - Rotate the knob to change the alarm time, press the button to activate/deactive the alarm. Simple
- **Wake-up light** - Integrated in the base of the enclosure. Also doubles as a nightlight.
- **Custom wake-up sounds** - Select built-in wake-up sounds, or upload you own via WiFi.
- **Frontlight** - Illuminates just the screen in the dark. Stays on when adjusting settings or alarm time.
- **Customizable** - Adjust the settings (volume, snooze duration, alarm sound, brightness levels...) directly on the device. No app needed.
- **3D-printed enclosure** - Designed with repairability in mind, without compromising on an elegant, timeless aesthetic. 
- **Open-source** - Make it your own!

## Hardware

- Elecrow CrowPanel ESP32-S3 5.79" e-paper HMI Display
- MAX98357A I2S amplifier board + 3W speaker
- SK6812 LED's
- EC11 rotary encoder
- NO-pushbuttons

## Status

This is a personal hobby project. Currently testing the first prototype

## Future improvements

- Eliminate WiFi: I want to avoid WiFi for time syncing, a future iteration might implement a RTC or DCF77 module
- Frontlight placement: With the current enclosure, the frontlight casts a shadow over the screen, making part of it difficult to read at night.
- Breakout PCB: All external components are now wired to the development board GPIO expander using pin header connectors. I want to make a breakout board that includes the amplifier and JST connectors for each component.
- Assembly: assembling the physical buttons, that are recessed in the enclosure itself, is now quite challenging.
