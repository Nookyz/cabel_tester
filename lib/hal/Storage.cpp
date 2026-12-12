#include "Storage.h"
#include <Preferences.h>
#include "Analyzer.h"

void Storage::load(cable::Wiring &w, cable::Calibration &c)
{
  w = cable::straightWiring();
  c.valid = false;
  Preferences p;
  if (!p.begin("tester", true))
    return;
  cable::Wiring sw;
  if (p.getBytes("wiring", &sw, sizeof(sw)) == sizeof(sw))
  {
    bool ok = true;
    for (int i = 0; i < cable::kWires; ++i)
      ok = ok && sw.to[i] < cable::kWires;
    if (ok)
      w = sw;
  }
  cable::Calibration sc;
  if (p.getBytes("cal", &sc, sizeof(sc)) == sizeof(sc))
    c = sc;
  p.end();
}

bool Storage::saveWiring(const cable::Wiring &w)
{
  Preferences p;
  if (!p.begin("tester", false))
    return false;
  const bool ok = p.putBytes("wiring", &w, sizeof(w)) == sizeof(w);
  p.remove("cal"); // калибровка относится к старым парам
  p.end();
  return ok;
}

bool Storage::saveCalibration(const cable::Calibration &c)
{
  Preferences p;
  if (!p.begin("tester", false))
    return false;
  const bool ok = p.putBytes("cal", &c, sizeof(c)) == sizeof(c);
  p.end();
  return ok;
}

void Storage::clear()
{
  Preferences p;
  if (!p.begin("tester", false))
    return;
  p.clear();
  p.end();
}
