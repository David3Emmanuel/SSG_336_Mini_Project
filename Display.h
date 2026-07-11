#pragma once;
#include <LiquidCrystal.h>

String pad(int x) {
  if (x < 10) return "0" + String(x);
  return String(x);
}


class _Display {
  LiquidCrystal lcd = LiquidCrystal(12, 11, 5, 4, 3, 2);

public:
  void begin() {
    lcd.begin(16, 2);
    lcd.clear();
    delay(500);
  }

  void show(String text, int row=0) {
    lcd.setCursor(0, row);
    lcd.print(text);
  }

  void showTime(int h, int m, int s, String mode) {
    String period = h < 12 ? "AM" : "PM";
    int h12 = h % 12;
    if (h12 == 0) h12 = 12;

    lcd.clear();
    this->show(mode);
    this->show(pad(h12) + ":" + pad(m) + ":" + pad(s) + " " + period, 1);
  }
};


static _Display Display;