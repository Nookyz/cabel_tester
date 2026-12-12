#pragma once
#include "Resistance.h"

// Эталонная распиновка и калибровка в NVS.
class Storage
{
public:
  void load(cable::Wiring &w, cable::Calibration &c);
  bool saveWiring(const cable::Wiring &w);
  bool saveCalibration(const cable::Calibration &c);
  void clear();
};
