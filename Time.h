#pragma once;
#include <Wire.h>
#include <DS3231.h>


class _Time {
  DS3231 rtc;
  bool h12, hPM;

public:
  _Time begin() {
    Wire.begin();
    return *this;
  }

  void set(int h, int m, int s=0) {
    rtc.setHour(h);
    rtc.setMinute(m);
    rtc.setSecond(s);
  }

  void get(int &h, int &m, int &s) {
    h = rtc.getHour(h12, hPM);
    m = rtc.getMinute();
    s = rtc.getSecond();

    
    if (h12) {
      if (hPM && h != 12) h += 12;  // 1–11 PM → 13–23
      if (!hPM && h == 12) h = 0;   // 12 AM → 0
    }
  }
};

static _Time Time;