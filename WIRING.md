# PaperWake — GPIO wiring overzicht

Bron: `include/PinConfig.h` — bij wijzigingen daar, dit bestand mee bijwerken.

## Al ingebouwd op het CrowPanel-bord (geen bekabeling nodig)

| Onderdeel | GPIO |
|---|---|
| E-paper SCK | 12 |
| E-paper MOSI | 11 |
| E-paper RST | 47 |
| E-paper DC | 46 |
| E-paper CS | 45 |
| E-paper BUSY | 48 |
| E-paper voeding (EPD_PWR) | 7 |
| MENU-knop | 2 |
| EXIT-knop | 1 |
| Rotate-switch UP | 6 |
| Rotate-switch DOWN | 4 |
| Rotate-switch CONF | 5 |
| TF-kaart SCK | 39 |
| TF-kaart MISO | 13 |
| TF-kaart MOSI | 40 |
| TF-kaart CS | 10 |
| TF-kaart voeding | 42 |
| POWER_LED (tijdelijke sound-indicator) | 41 |

## Losse componenten die zelf bekabeld worden

| Onderdeel | GPIO | Status |
|---|---|---|
| EC11-encoder A | 9 | ✅ bekabeld & bevestigd werkend |
| EC11-encoder B | 16 | ✅ bekabeld & bevestigd werkend |
| EC11-encoder SW-knop | 15 | ✅ bekabeld & bevestigd werkend |
| MAX98357A I2S BCLK | 8 | ✅ bekabeld & bevestigd werkend |
| MAX98357A I2S LRC | 18 | ✅ bekabeld & bevestigd werkend |
| MAX98357A I2S DIN | 17 | ✅ bekabeld & bevestigd werkend |
| MAX98357A SD/GAIN | — | vast op 3.3V, geen GPIO nodig |
| SK1612 LED-strip DIN | 14 | ✅ bekabeld & bevestigd werkend (BIN, indien aanwezig, mee op dezelfde pin) |
| Externe "Snooze"-knop | 20 | ✅ bekabeld & bevestigd werkend |
| Externe "Alarm on/off"-knop | 19 | ✅ bekabeld & bevestigd werkend |

## Nog vrije pinnen (expansion header)

- GPIO 38
- GPIO 21
- GPIO 3 — bewust vermeden, boot-strapping-pin
