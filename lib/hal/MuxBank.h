#pragma once
#include <Arduino.h>

// Индексы контактов 0..23; -1 = не подключать эту сторону.
class MuxBank
{
public:
  void begin();
  void select(int a, int b); // DRIVE остаётся выключенным
  void drive(bool on);
  void off();
};
