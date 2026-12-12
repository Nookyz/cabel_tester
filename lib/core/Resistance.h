#pragma once
#include "Types.h"

namespace cable
{

  struct Calibration
  {
    float offset[kWires];
    bool valid;
  };

  // R = Uжилы / Uref * Rref. false, если тока нет или значение невозможное.
  bool computeOhms(float vDut, float vRef, float rRef, float &ohms);

  // Сопротивление сверх эталонного кабеля.
  float relativeOhms(float raw, const Calibration &cal, uint8_t wire);

} // namespace cable
