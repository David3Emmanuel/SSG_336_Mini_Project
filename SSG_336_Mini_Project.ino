#include "Time.h"
#include "Display.h"
#include "Settings.h"
#include "Alarm.h"
#include "Button.h"

const int buzzer = 8;
const int reedSwitch = 9;
Button hourButton(10);
Button minuteButton(13);

/********************************/
/*         SETTINGS             */
/********************************/

const int MARGIN = 30;
const int DISPLAY_TIME     = 3000;
const int SETTINGS_TIMEOUT = 5000;

/********************************/

unsigned long lastButtonPress = 0;

void setup() {

  pinMode(reedSwitch, INPUT_PULLUP);

  Time.begin().set(20, 45);
  Settings.begin(20, 50);
  Alarm.begin(buzzer, MARGIN);
  Display.begin();

  hourButton.onClick([]() {
    if (Alarm.isActive()) { Alarm.snooze(); return; }
    Settings.incrementHour();
    lastButtonPress = millis();
  });
  minuteButton.onClick([]() {
    if (Alarm.isActive()) { Alarm.snooze(); return; }
    Settings.incrementMinute();
    lastButtonPress = millis();
  });
}

void loop() {
  hourButton.update();
  minuteButton.update();

  int h, m, s;
  Time.get(h, m, s);

  bool open = !digitalRead(reedSwitch);

  //////////////////////////////////////

  int now = h*60 + m;
  bool shouldAlarm = Alarm.update(now, open);

  //////////////////////////////////////

  static unsigned long lastDisplayToggle = 0;
  static bool showAlarmTime = false;

  bool changingSettings = millis() - lastButtonPress < SETTINGS_TIMEOUT;

  if (changingSettings) {
    showAlarmTime = true;
    lastDisplayToggle = millis();
  } else if (millis() - lastDisplayToggle >= DISPLAY_TIME) {
    showAlarmTime = !showAlarmTime;
    lastDisplayToggle = millis();
  }

  if (showAlarmTime) {
    Display.showTime(Settings.h, Settings.m, 0, "Alarm Time");
  } else {
    Display.showTime(h, m, s, "Current Time");
  }

  delay(100);
}
