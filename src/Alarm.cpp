#include "Alarm.h"

#include "AlarmSettings.h"
#include "SettingsMenu.h"

namespace {
int lastTriggeredMinuteOfDay = -1;
int snoozeUntilMinuteOfDay = -1; // -1 = no active snooze
}

bool checkAlarmTrigger(const struct tm &now) {
  int minuteOfDay = now.tm_hour * 60 + now.tm_min;

  if (snoozeUntilMinuteOfDay >= 0) {
    if (minuteOfDay != snoozeUntilMinuteOfDay) return false;
    snoozeUntilMinuteOfDay = -1;
    lastTriggeredMinuteOfDay = minuteOfDay;
    return true;
  }

  AlarmTime alarm = getAlarm();
  if (!alarm.enabled) return false;
  if (now.tm_hour != alarm.hour || now.tm_min != alarm.minute) return false;
  if (minuteOfDay == lastTriggeredMinuteOfDay) return false;

  lastTriggeredMinuteOfDay = minuteOfDay;
  return true;
}

void snoozeAlarm(const struct tm &now) {
  int minuteOfDay = now.tm_hour * 60 + now.tm_min;
  snoozeUntilMinuteOfDay = (minuteOfDay + getSnoozeMinutes()) % (24 * 60);
}

void cancelSnooze() {
  snoozeUntilMinuteOfDay = -1;
}
