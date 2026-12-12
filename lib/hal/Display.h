#pragma once
#include <Arduino.h>

// SSD1306 128x64 I2C (0x3C). Без дисплея всё работает через Serial.
class Display
{
public:
  void begin();
  void show(const char *title, const String &body = String());

private:
  bool present_ = false;
};
