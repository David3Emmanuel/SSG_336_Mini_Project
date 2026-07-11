#pragma once;
class _Settings {

public:
  int h, m;

  void begin(int h, int m) {
    this->h = h;
    this->m = m;
  }

  void incrementHour() {
    Serial.println("Hour++");
    h = (h + 1) % 24;
  }

  void incrementMinute() {
    Serial.println("Minute++");
    m = (m + 5) % 60;
  }

  int getAlarmTime() {
    return h*60 + m;
  }
};

static _Settings Settings;