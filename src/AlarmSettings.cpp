#include "AlarmSettings.h"

#include <Preferences.h>

namespace {
Preferences prefs;
// Named storedAlarm, not "alarm" — that collides with POSIX
// unsigned alarm(unsigned) pulled in transitively via unistd.h.
AlarmTime storedAlarm = {7, 0, true};
AlarmTime draft = storedAlarm;

void persist() {
  prefs.putUChar("hour", storedAlarm.hour);
  prefs.putUChar("minute", storedAlarm.minute);
  prefs.putBool("enabled", storedAlarm.enabled);
}
} // namespace

void initAlarmSettings() {
  prefs.begin("paperwake", false);
  storedAlarm.hour = prefs.getUChar("hour", 7);
  storedAlarm.minute = prefs.getUChar("minute", 0);
  storedAlarm.enabled = prefs.getBool("enabled", true);
}

AlarmTime getAlarm() { return storedAlarm; }

void setAlarmEnabled(bool enabled) {
  storedAlarm.enabled = enabled;
  persist();
}

void beginAlarmEdit() {
  draft = storedAlarm;
}

void adjustAlarmEditMinutes(int deltaMinutes) {
  int totalMinutes = draft.hour * 60 + draft.minute;
  totalMinutes = ((totalMinutes + deltaMinutes) % 1440 + 1440) % 1440;
  draft.hour = totalMinutes / 60;
  draft.minute = totalMinutes % 60;
}

void cancelAlarmEdit() {
  // Draft simply discarded; persisted alarm is untouched.
}

void commitAlarmEdit() {
  storedAlarm.hour = draft.hour;
  storedAlarm.minute = draft.minute;
  persist();
}

AlarmTime getAlarmDraft() { return draft; }
