#include "Buttons.h"
#include "Settings.h"

void Buttons::begin()
{
  if (!params::kUseButtons)
    return;
  pinMode(pins::kBtnNext, INPUT);
  pinMode(pins::kBtnOk, INPUT);
  pinMode(pins::kBtnBack, INPUT);
}

Button Buttons::poll()
{
  if (!params::kUseButtons)
    return Button::None;
  Button now = Button::None;
  if (!digitalRead(pins::kBtnNext))
    now = Button::Next;
  else if (!digitalRead(pins::kBtnOk))
    now = Button::Ok;
  else if (!digitalRead(pins::kBtnBack))
    now = Button::Back;
  if (now != raw_)
  {
    raw_ = now;
    since_ = millis();
  }
  if (millis() - since_ > 30 && raw_ != stable_)
  {
    stable_ = raw_;
    return stable_;
  }
  return Button::None;
}
