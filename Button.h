#pragma once;
class Button {

  int pin;
  bool previouslyPressed = false;
  void (*handler)() = nullptr;

public:
  Button(int pin) {
    this->pin = pin;
  }

  bool isPressed() {
    return !digitalRead(pin);
  }

  void update() {
    bool pressed = isPressed();
    if (previouslyPressed && !pressed && handler) {
      handler();
    }
    previouslyPressed = pressed;
  }

  void onClick(void (*handler)()) {
    pinMode(pin, INPUT_PULLUP);
    this->handler = handler;
  }
};