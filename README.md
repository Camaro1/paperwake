# PaperWake

Een wekker op basis van een [Elecrow CrowPanel ESP32-S3 5.79" e-paper HMI-scherm](https://www.elecrow.com/), volledig zelfgebouwde firmware (Arduino/PlatformIO).

## Functies

- Klok + alarm met e-paper scherm (partial refresh waar mogelijk, full refresh om ghosting te resetten)
- Alarmtijd instellen via een rotary encoder: draaien past de minuten aan, de encoder-knop wisselt tussen uur/minuut
- Instellingenmenu (Alarm / Light / System) bedienbaar via fysieke knoppen
- Geluid afspelen vanaf SD-kaart (MP3/WAV via ESP8266Audio) met achtergrond-preloading, volumecurve en fade-in; ingebouwde fallback-toon als er geen SD-kaart aanwezig is
- Eigen wekgeluid uploaden via een lokale webserver (WiFi)
- WiFi-provisioning via een access point + QR-code wanneer er nog geen (werkende) WiFi-configuratie is
- Automatische tijdsynchronisatie (NTP), veerkrachtig tegen WiFi-uitval
- SK1612 RGBW LED-strip, opgesplitst in twee segmenten: een wake-up-light (geleidelijke ramp voor het alarm, dubbelt als nachtlampje) en een frontlight (verlicht het scherm zelf)
- Snooze-knop en losse alarm on/off-knop

## Hardware

Zie [WIRING.md](WIRING.md) voor het volledige GPIO-overzicht (wat al ingebouwd zit op het CrowPanel-bord versus wat zelf bekabeld is: encoder, I2S-versterker, LED-strip, externe knoppen).

## Bouwen en flashen

Vereist [PlatformIO](https://platformio.org/).

```bash
cp include/secrets.h.example include/secrets.h
# vul WIFI_SSID en WIFI_PASSWORD in include/secrets.h in

pio run -e esp32-s3-devkitc-1 -t upload
```

Beschikbare build-omgevingen (`platformio.ini`):

- `esp32-s3-devkitc-1` — hoofdfirmware, voor een scherm zonder schade
- `settings-shifted` — zelfde firmware, maar het instellingenmenu wordt een aantal pixels naar rechts verschoven (`SETTINGS_X_SHIFT`) om rond een beschadigde linkerschermrand heen te werken
- `led_strip_test` — losse test-sketch om de LED-strip (wake-up-light/frontlight, apart aanspreekbaar) op hardware te verifiëren, los van de hoofdfirmware

## Status

Persoonlijk hobbyproject, nog in ontwikkeling.
