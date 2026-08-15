#include "Light.h"

#include <NeoPixelBus.h>
#include <NeoPixelBusLg.h>

#include "AlarmSettings.h"
#include "PinConfig.h"
#include "SettingsMenu.h"

namespace {

constexpr uint16_t kLedCount = 17;
constexpr uint16_t kWakeupSegmentStart = 0;
constexpr uint16_t kWakeupSegmentCount = 11;
constexpr uint16_t kFrontlightSegmentStart = 11;
constexpr uint16_t kFrontlightSegmentCount = 6;

constexpr unsigned long kFrontlightOnMs = 10000;   // full brightness duration after a manual trigger
constexpr unsigned long kFrontlightFadeMs = 5000;  // fade-out duration after that
constexpr unsigned long kNightLightFadeMs = 1000;  // fade duration on each on/off toggle
// Grace period the frontlight stays at full brightness for after
// frontlightKeepAlive (see updateLight()) drops back to false — e.g.
// leaving Settings back to the plain clock face — before it starts
// fading out, same as if it had just been (re)triggered that far in
// advance. Also reused as the interval frontlightKeepAlive re-arms
// itself by while it's true (see updateLight()), which is what keeps
// the light held on for as long as that stays true, however much
// longer than kFrontlightOnMs that ends up being.
constexpr unsigned long kFrontlightGraceMs = 3000;

// Fixed brightness for the two manual states — not tied to the
// wake-up ramp's own Intensity setting, which only governs the
// automatic before-alarm ramp.
// Frontlight color/brightness user-calibrated by eye on the real panel
// via hw_tests/led_strip_test.cpp's "front" target — warmer and dimmer
// than a plain white value alone.
constexpr uint8_t kFrontlightTargetWhite = 20;
constexpr uint8_t kFrontlightTargetRed = 17;
constexpr uint8_t kNightLightWhite = 120;

// SK1612 (RGBW, 4 bytes/pixel) — swapped in for the WS2805 (RGBCCT)
// originally planned here. Two things are unverified until tested on
// real hardware (same as the WS2805's color order was):
// - Color order: NeoGrbwFeature (G,R,B,W) is the common wire order for
//   this WS2812-family style of RGBW chip — swap to NeoRgbwFeature (or
//   another Neo4ByteFeature permutation) if channels come out wrong.
// - Protocol timing: no dedicated "Sk1612" method exists in NeoPixelBus
//   (unlike Sk6812, which has its own distinct timing profile) and no
//   public datasheet was found for this specific chip, so this
//   defaults to NeoWs2812xMethod (the common 800kHz WS2812-family
//   timing most RGBW chips of this style use) — if the strip flickers
//   or shows garbled colors, try NeoSk6812Method instead (see
//   hw_tests/led_strip_test.cpp, which has both readily swappable for
//   exactly this kind of on-hardware verification).
//
// NeoPixelBusLg (not plain NeoPixelBus) specifically so this applies
// the same NeoGammaEquationMethod gamma correction that
// hw_tests/led_strip_test.cpp's identical NeoPixelBusLg<...> gets by
// default (even at full luminance) — without it, raw values dialed in
// on that test tool (which are gamma-corrected before hitting the
// LEDs) looked far dimmer there than the same raw numbers sent
// uncorrected through a plain NeoPixelBus here. Luminance is left at
// its default 255 (no additional dimming) so gamma is the only active
// correction, matching the test tool's default state.
NeoPixelBusLg<NeoGrbwFeature, NeoWs2812xMethod> strip(kLedCount, LED_STRIP_DATA);

// 0 = inactive (never triggered, or its fade-out fully completed).
// Otherwise the millis() deadline full brightness holds until, after
// which a kFrontlightFadeMs fade to 0 begins — set to
// millis()+kFrontlightOnMs by triggerFrontlight(), and continuously
// pushed kFrontlightGraceMs further into the future for as long as
// frontlightKeepAlive stays true (see updateLight()), which is what
// lets an active UI state hold the light on far longer than
// kFrontlightOnMs while never resurrecting one that's already off.
unsigned long frontlightHoldUntilMs = 0;
bool nightLightOn = false;
// millis() at the most recent toggleNightLight()/stopWakeupLight() —
// underflowed on purpose so nightLightActive() reads false from boot
// (an un-underflowed 0 would look like "just toggled off" for
// nightLightActive()'s first kNightLightFadeMs after boot, since
// millis() also starts near 0, causing a spurious brief fade-out flash).
unsigned long nightLightToggledAtMs = 0 - kNightLightFadeMs;

// Last-sent state per segment — .Show() is a real RMT transfer, only
// call it when something actually changed, same reasoning as
// EpaperDisplay.cpp only partial-refreshing on an actual change. (Not
// much of a saving while a fade is actively animating — the value
// changes most ticks anyway — but avoids needless Show() calls while
// idle/off or holding steady.)
RgbwColor lastFrontlightColor(1, 1, 1, 1); // impossible-to-start-at value forces the first Show()
RgbwColor lastWakeupColor(1, 1, 1, 1);

void setSegment(uint16_t start, uint16_t count, RgbwColor color) {
  for (uint16_t i = 0; i < count; i++) strip.SetPixelColor(start + i, color);
}

// 1.0 until frontlightHoldUntilMs, then a linear fade to 0 over
// kFrontlightFadeMs, then inactive (0) from then on. Clears its own
// state once the fade fully completes, so triggering later starts a
// clean new cycle rather than resuming a stale one. Returned as a
// 0..1 fraction (rather than a single brightness byte) so it can scale
// both the white and red channels of the calibrated frontlight color
// together.
float frontlightFraction() {
  if (frontlightHoldUntilMs == 0) return 0.0f;
  long remaining = (long)(frontlightHoldUntilMs - millis());
  if (remaining > 0) return 1.0f;
  unsigned long fadeElapsed = (unsigned long)(-remaining);
  if (fadeElapsed >= kFrontlightFadeMs) {
    frontlightHoldUntilMs = 0;
    return 0.0f;
  }
  return 1.0f - (float)fadeElapsed / (float)kFrontlightFadeMs;
}

// Linear fade between the two fixed endpoints (0 / kNightLightWhite)
// over kNightLightFadeMs, in whichever direction nightLightOn's last
// toggle set as the target. Toggling again before a fade finishes
// jumps to the new fade's own start point rather than continuing
// smoothly from the interrupted value — a minor edge case, not worth
// tracking the live interrupted value for.
uint8_t nightLightBrightness() {
  unsigned long elapsed = millis() - nightLightToggledAtMs;
  uint8_t from = nightLightOn ? 0 : kNightLightWhite;
  uint8_t to = nightLightOn ? kNightLightWhite : 0;
  if (elapsed >= kNightLightFadeMs) return to;
  float fraction = (float)elapsed / (float)kNightLightFadeMs;
  return (uint8_t)(from + (to - from) * fraction);
}

// Whether the night light should still be driving the wake-up segment
// right now — true while it's the target state, and for a further
// kNightLightFadeMs after being turned off (so the fade-out actually
// gets to run before the automatic ramp/off takes back over).
bool nightLightActive() {
  return nightLightOn || (millis() - nightLightToggledAtMs < kNightLightFadeMs);
}

// Minutes from `now` until the next occurrence of hour:minute — same
// calculation as EpaperDisplay.cpp's private minutesUntil() (small
// enough to duplicate here rather than add a cross-module dependency
// for one arithmetic helper). Note the wraparound this relies on: the
// instant the alarm's own minute matches "now" (i.e. it just fired),
// this reports ~24h rather than 0 — which is exactly what makes the
// automatic ramp naturally fall back to "off" right after ringing
// starts, without updateLight() needing to special-case that moment.
int minutesUntil(const struct tm &now, int hour, int minute) {
  int nowMinutes = now.tm_hour * 60 + now.tm_min;
  int targetMinutes = hour * 60 + minute;
  int delta = targetMinutes - nowMinutes;
  if (delta <= 0) delta += 24 * 60;
  return delta;
}

} // namespace

void initLight() {
  strip.Begin();
  strip.ClearTo(RgbwColor(0));
  strip.Show();
}

void triggerFrontlight() { frontlightHoldUntilMs = millis() + kFrontlightOnMs; }

void toggleNightLight() {
  nightLightOn = !nightLightOn;
  nightLightToggledAtMs = millis();
}

void stopWakeupLight() {
  // Instant, not faded — dismissing the alarm should cut everything
  // off cleanly, not linger through a 1s fade. Backdating the toggle
  // timestamp makes nightLightActive() immediately report false.
  nightLightOn = false;
  nightLightToggledAtMs = millis() - kNightLightFadeMs;
}

void updateLight(const struct tm &now, bool ringing, bool frontlightKeepAlive) {
  bool changed = false;

  // Frontlight segment: independent on-timer + fade-out, no priority
  // list — except frontlightKeepAlive, which (only while the light is
  // already active — see frontlightHoldUntilMs's comment) keeps
  // re-arming a fresh kFrontlightGraceMs window so it can't dim out
  // while e.g. Settings is open, however much longer than the normal
  // kFrontlightOnMs that ends up taking. The moment it goes false
  // again, whatever window was most recently armed (this, or a plain
  // triggerFrontlight()) plays out normally.
  if (frontlightKeepAlive && frontlightHoldUntilMs != 0) {
    frontlightHoldUntilMs = millis() + kFrontlightGraceMs;
  }
  float frontlightFrac = frontlightFraction();
  RgbwColor frontlightColor((uint8_t)(kFrontlightTargetRed * frontlightFrac), 0, 0,
                             (uint8_t)(kFrontlightTargetWhite * frontlightFrac));
  if (!(frontlightColor == lastFrontlightColor)) {
    setSegment(kFrontlightSegmentStart, kFrontlightSegmentCount, frontlightColor);
    lastFrontlightColor = frontlightColor;
    changed = true;
  }

  // Wake-up-light segment: ringing > manual night light (incl. its own
  // fade-out tail) > automatic before-alarm ramp > off, in that
  // priority order. A plain white brightness fade, not a
  // color-changing sunrise effect (tried, then explicitly reverted per
  // user request).
  //
  // Both the ringing-brightness and the ramp are gated on
  // getLightEnabled() — that setting means "the automatic wake-up
  // light is off," full stop, not just "don't start the ramp early."
  // The manual night light stays independent of it on purpose: it's a
  // deliberate manual override, not part of the automatic behavior the
  // setting controls.
  RgbwColor wakeupColor(0);
  if (ringing && getLightEnabled()) {
    // Full brightness — ignores the Intensity cap, which only bounds
    // the *ramp*, not the alarm itself.
    wakeupColor = RgbwColor(0, 0, 0, 255);
  } else if (nightLightActive()) {
    wakeupColor = RgbwColor(0, 0, 0, nightLightBrightness());
  } else if (getLightEnabled()) {
    int durationMin = getLightDurationMinutes();
    if (durationMin > 0) {
      int minsUntilAlarm = minutesUntil(now, getAlarm().hour, getAlarm().minute);
      static int lastLoggedMinsUntil = -999;
      if (minsUntilAlarm != lastLoggedMinsUntil) {
        lastLoggedMinsUntil = minsUntilAlarm;
        Serial.printf("[Light] ramp check: minsUntilAlarm=%d durationMin=%d alarm=%02d:%02d now=%02d:%02d\n",
                      minsUntilAlarm, durationMin, getAlarm().hour, getAlarm().minute, now.tm_hour, now.tm_min);
      }
      if (minsUntilAlarm <= durationMin) {
        float elapsedFraction = 1.0f - (float)minsUntilAlarm / (float)durationMin;
        if (elapsedFraction < 0.0f) elapsedFraction = 0.0f;
        float intensityFraction = getLightIntensityPercent() / 100.0f;
        wakeupColor = RgbwColor(0, 0, 0, (uint8_t)(255.0f * intensityFraction * elapsedFraction));
      }
    }
  }
  if (!(wakeupColor == lastWakeupColor)) {
    setSegment(kWakeupSegmentStart, kWakeupSegmentCount, wakeupColor);
    lastWakeupColor = wakeupColor;
    changed = true;
  }

  if (changed) strip.Show();
}
