#include "Resistance.h"

namespace cable
{

  bool computeOhms(float vDut, float vRef, float rRef, float &ohms)
  {
    if (vRef < 0.05f || vDut < -0.01f)
      return false;
    ohms = vDut / vRef * rRef;
    return true;
  }

  float relativeOhms(float raw, const Calibration &cal, uint8_t wire)
  {
    return cal.valid ? raw - cal.offset[wire] : raw;
  }

} // namespace cable
