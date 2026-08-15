#pragma once

#include <time.h>

struct AlarmTime {
  uint8_t hour;
  uint8_t minute;
  bool enabled;
};

// Returns true exactly once per matching minute (guards against
// re-triggering every loop iteration within the same minute). Reads
// the persisted alarm from AlarmSettings.
bool checkAlarmTrigger(const struct tm &now);

// Suppresses the normal schedule for kSnoozeMinutes and triggers
// checkAlarmTrigger() once instead when that time is reached.
void snoozeAlarm(const struct tm &now);

// Cancels a pending snooze without triggering it. Call when the alarm
// is dismissed for good while a snooze is still scheduled — otherwise
// that stale snooze would still fire checkAlarmTrigger() later.
void cancelSnooze();
