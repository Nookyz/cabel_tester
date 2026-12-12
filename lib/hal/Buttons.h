#pragma once
#include <Arduino.h>

enum class Button : uint8_t
{
  None,
  Next,
  Ok,
  Back
};

class Buttons
{
public:
  void begin();
  Button poll(); // одно событие на нажатие

private:
  Button stable_ = Button::None, raw_ = Button::None;
  uint32_t since_ = 0;
};
