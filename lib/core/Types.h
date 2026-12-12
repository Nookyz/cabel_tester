#pragma once
#include <stdint.h>

namespace cable
{

  constexpr uint8_t kWires = 24;
  constexpr uint32_t kAllWires = (1UL << kWires) - 1;

  // Бит j в rows[i] равен 1, если контакт A(i) соединён с контактом B(j).
  // Индексы 0..23 соответствуют жилам 1..24.
  struct Matrix
  {
    uint32_t rows[kWires];
  };

  // Ожидаемая распиновка: A(i) должен приходить на B(to[i]).
  struct Wiring
  {
    uint8_t to[kWires];
  };

  enum class Status : uint8_t
  {
    Ok,
    Open,
    Short,
    Miswire
  };

  struct WireResult
  {
    Status status;
    uint32_t aGroup; // все контакты A, электрически связанные с этой жилой
    uint32_t bGroup; // все контакты B в той же группе
  };

  struct Report
  {
    WireResult wires[kWires];
    bool passed;
  };

} // namespace cable
