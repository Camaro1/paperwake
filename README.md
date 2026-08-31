# PaperWake

PaperWake is a simple, distraction-free E-ink alarm clock. No apps, no subscriptions, just a clock that wakes you up without distractions.

## Features

- **5.79" E-ink screen** - Pleasant for the eyes.
- **Physical controls** - Rotate the knob to change the alarm time, press the button behind it to activate/deactivate the alarm. Simple.
- **Wake-up light** - Integrated in the base of the enclosure. Also doubles as a nightlight.
- **Custom wake-up sounds** - Select built-in wake-up sounds, or upload your own via WiFi.
- **Frontlight** - Illuminates just the screen in the dark. Stays on when adjusting settings or alarm time.
- **Customizable** - Adjust the settings (volume, snooze duration, alarm sound, brightness levels...) directly on the device. No app required.
- **3D-printed enclosure** - Designed with repairability in mind, without compromising on an elegant, timeless aesthetic. 
- **Open-source software** - Make it your own!

## Hardware

- **Display + MCU:** Elecrow CrowPanel ESP32-S3 5.79" e-paper HMI Display
- **Audio:** MAX98357A I2S amplifier  + 3W speaker
- **Lighting:** SK6812 LEDs
- **Inputs:** EC11 rotary encoder + NO-pushbuttons

The print files for the enclosure can be found on my [Printables page](https://www.printables.com/model/1829351-paperwake-an-esp32-powered-e-ink-alarm-clock)

## Building

Requires [PlatformIO](https://platformio.org/).

```bash
cp include/secrets.h.example include/secrets.h
# fill in WIFI_SSID and WIFI_PASSWORD in include/secrets.h

pio run -e esp32-s3-devkitc-1 -t upload
```

See [WIRING.md](WIRING.md) for the full GPIO/pinout reference.

## Status

This is a personal project and still a work in progress... The first prototype is being tested and refined.

## Future improvements

- No power indication: If there is a power outage, the screen "freezes" the current time (given the nature of the E-ink display). A small battery or supercapacitor can be added to draw a warning on the screen before shutting down.
- Eliminate WiFi-dependency: Avoid relying on WiFi for time synchronization. A future iteration might use an RTC or DCF77 module instead.
- Frontlight placement: The current enclosure causes the frontlight to cast a shadow over part of the screen, making it difficult to read in the dark.
- Breakout PCB: Currently, all external components are wired to the development board's GPIO expander using pin headers. A future breakout PCB could integrate the amplifier and provide JST connectors for each external component.
- Assembly: Improve mounting system for the (recessed)  physical buttons, which are currently challenging to assemble.

## A note on AI

I used Claude quite extensively while developing the firmware for PaperWake. I designed the architecture, UI and overall functionality myself, but relied on AI for a lot of the actual code generation, debugging and iteration.

I’m sharing this because I think it’s useful context when looking at the code. I’m not a professional software developer, and AI made it possible for me to build a GUI and firmware that’s way beyond what I could have written from scratch.
