#pragma once
#include "Meter.h"
#include "MuxBank.h"
#include "Types.h"

class Scanner
{
public:
  Scanner(MuxBank &mux, Meter &meter) : mux_(mux), meter_(meter) {}
  bool probe(int a, int b);
  uint32_t row(int a);
  void scan(cable::Matrix &m);
  // Три прохода; возвращает маску жил A с меняющимся результатом.
  uint32_t scanStable(cable::Matrix &m);
  // Сырое сопротивление пути A(a) -> B(b), нужен ADS1115.
  bool measure(int a, int b, float &ohms);

private:
  MuxBank &mux_;
  Meter &meter_;
};
