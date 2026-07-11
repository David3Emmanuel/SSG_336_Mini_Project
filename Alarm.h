#pragma once;
#include "Settings.h"

const int BEEP_ON_MS  = 300;
const int BEEP_OFF_MS = 500;

class _Alarm {
  int pin;
  int margin;
  int lastOpened;
  unsigned long lastBeepToggle = 0;
  bool beepState = false;
  bool active = false;
  bool snoozed = false;
  int savedH, savedM;

  int defaultLastOpened() {
    return (Settings.getAlarmTime() - 2 * margin + 1440) % 1440;
  }

  bool isWithin(int time) {
    int windowStart = Settings.getAlarmTime() - margin;
    int windowEnd   = Settings.getAlarmTime() + margin;

    if (windowStart < 0) {
      return time >= (windowStart + 1440) || time <= windowEnd;
    } else if (windowEnd >= 1440) {
      return time >= windowStart || time <= (windowEnd - 1440);
    } else {
      return time >= windowStart && time <= windowEnd;
    }
  }

public:
  void begin(int buzzerPin, int marginMinutes) {
    pin = buzzerPin;
    margin = marginMinutes;
    lastOpened = defaultLastOpened();
    pinMode(pin, OUTPUT);
  }

  bool isActive() { return active; }

  void snooze() {
    savedH = Settings.h;
    savedM = Settings.m;
    snoozed = true;
    active = false;
    digitalWrite(pin, LOW);
    beepState = false;
  }

  // Returns true if the alarm is currently active
  bool update(int now, bool doorOpen) {
    if (snoozed) {
      if (doorOpen) {
        Settings.h = savedH;
        Settings.m = savedM;
        lastOpened = now;
        snoozed = false;
      }
      return false;
    }
    bool withinPeriod = isWithin(now);

    bool shouldAlarm = false;

    if (withinPeriod) {
      if (doorOpen) lastOpened = now;
      if (now >= Settings.getAlarmTime() && !isWithin(lastOpened)) {
        shouldAlarm = true;
      }
    } else {
      lastOpened = defaultLastOpened();
    }

    if (!shouldAlarm) {
      digitalWrite(pin, LOW);
      beepState = false;
    } else {
      unsigned long now_ms = millis();
      unsigned long interval = beepState ? BEEP_ON_MS : BEEP_OFF_MS;
      if (now_ms - lastBeepToggle >= interval) {
        beepState = !beepState;
        digitalWrite(pin, beepState ? HIGH : LOW);
        lastBeepToggle = now_ms;
      }
    }

    active = shouldAlarm;
    return shouldAlarm;
  }
};

static _Alarm Alarm;
