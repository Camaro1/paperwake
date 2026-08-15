#pragma once

#include "Alarm.h"

void initAlarmSettings(); // loads persisted alarm from NVS (or defaults)

AlarmTime getAlarm(); // the persisted, active alarm
void setAlarmEnabled(bool enabled); // persists immediately

// Editing session: adjustments happen on a draft copy and are only
// applied to the real alarm (and persisted) on commit.
void beginAlarmEdit();
void adjustAlarmEditMinutes(int deltaMinutes); // wraps across the whole day
void cancelAlarmEdit();
void commitAlarmEdit();
AlarmTime getAlarmDraft();
