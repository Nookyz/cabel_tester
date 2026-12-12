#include "Scanner.h"
#include "Resistance.h"
#include "Settings.h"

bool Scanner::probe(int a, int b)
{
  mux_.select(a, b);
  mux_.drive(true);
  delayMicroseconds(params::kSettleUs);
  const bool hit = meter_.connected();
  mux_.drive(false);
  return hit;
}

uint32_t Scanner::row(int a)
{
  uint32_t bits = 0;
  for (int b = 0; b < cable::kWires; ++b)
    if (probe(a, b))
      bits |= 1UL << b;
  return bits;
}

void Scanner::scan(cable::Matrix &m)
{
  for (int a = 0; a < cable::kWires; ++a)
    m.rows[a] = row(a);
  mux_.off();
}

uint32_t Scanner::scanStable(cable::Matrix &m)
{
  scan(m);
  uint32_t unstable = 0;
  for (int pass = 0; pass < 2; ++pass)
  {
    cable::Matrix again;
    scan(again);
    for (int a = 0; a < cable::kWires; ++a)
      if (again.rows[a] != m.rows[a])
        unstable |= 1UL << a;
  }
  return unstable;
}

bool Scanner::measure(int a, int b, float &ohms)
{
  float dutOn, refOn, dutOff, refOff;
  mux_.select(a, b);
  mux_.drive(true);
  delay(2);
  bool ok = meter_.readDut(dutOn) && meter_.readRef(refOn);
  mux_.drive(false);
  delay(2);
  ok = ok && meter_.readDut(dutOff) && meter_.readRef(refOff);
  mux_.off();
  return ok && cable::computeOhms(dutOn - dutOff, refOn - refOff,
                                  params::kRefOhm, ohms);
}
