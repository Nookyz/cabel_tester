#include "Analyzer.h"

namespace cable
{

  Wiring straightWiring()
  {
    Wiring w;
    for (uint8_t i = 0; i < kWires; ++i)
      w.to[i] = i;
    return w;
  }

  // true, если в маске больше одной единицы
  static bool several(uint32_t mask) { return (mask & (mask - 1)) != 0; }

  Report analyze(const Matrix &m, const Wiring &expected)
  {
    Report report;
    report.passed = true;

    for (uint8_t i = 0; i < kWires; ++i)
    {
      uint32_t a = 1UL << i;
      uint32_t b = m.rows[i] & kAllWires;

      // Расширяем группу, пока находятся новые связанные контакты.
      bool grown = true;
      while (grown)
      {
        grown = false;
        for (uint8_t k = 0; k < kWires; ++k)
        {
          const uint32_t row = m.rows[k] & kAllWires;
          const uint32_t bit = 1UL << k;
          if ((row & b) && (!(a & bit) || (row & ~b)))
          {
            a |= bit;
            b |= row;
            grown = true;
          }
        }
      }

      WireResult &r = report.wires[i];
      r.aGroup = a;
      r.bGroup = b;

      if (b == 0)
        r.status = Status::Open;
      else if (several(a) || several(b))
        r.status = Status::Short;
      else if (b == (1UL << expected.to[i]))
        r.status = Status::Ok;
      else
        r.status = Status::Miswire;

      if (r.status != Status::Ok)
        report.passed = false;
    }
    return report;
  }

  const char *statusName(Status s)
  {
    switch (s)
    {
    case Status::Ok:
      return "OK";
    case Status::Open:
      return "OPEN";
    case Status::Short:
      return "SHORT";
    case Status::Miswire:
      return "MISWIRE";
    }
    return "?";
  }

} // namespace cable
