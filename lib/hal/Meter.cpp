#include "Meter.h"
#include <Wire.h>
#include <math.h>
#include "Settings.h"

static const uint8_t kAds = 0x48;

void Meter::begin()
{
  pinMode(pins::kSense, INPUT);
  Wire.beginTransmission(kAds);
  ads_ = Wire.endTransmission() == 0;
}

bool Meter::connected()
{
  return analogReadMilliVolts(pins::kSense) > params::kSenseThresholdMv;
}

bool Meter::convert(uint8_t mux, uint8_t pga, int16_t &raw)
{
  // single-shot, 128 SPS, компаратор выключен
  const uint16_t cfg = 0x8000 | (mux << 12) | (pga << 9) | 0x0100 | 0x0083;
  Wire.beginTransmission(kAds);
  Wire.write(0x01);
  Wire.write(cfg >> 8);
  Wire.write(cfg & 0xFF);
  if (Wire.endTransmission() != 0)
    return false;
  delay(9);
  Wire.beginTransmission(kAds);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0)
    return false;
  if (Wire.requestFrom(kAds, (uint8_t)2) != 2)
    return false;
  const uint8_t hi = Wire.read();
  const uint8_t lo = Wire.read();
  raw = (int16_t)((hi << 8) | lo);
  return true;
}

// Сначала грубый диапазон, затем самый чувствительный подходящий.
bool Meter::read(uint8_t mux, float &volts)
{
  static const float fsr[] = {6.144f, 4.096f, 2.048f, 1.024f, 0.512f, 0.256f};
  int16_t raw;
  if (!ads_ || !convert(mux, 1, raw))
    return false;
  volts = raw * fsr[1] / 32768.0f;
  uint8_t pga = 1;
  while (pga < 5 && fabsf(volts) < 0.9f * fsr[pga + 1])
    ++pga;
  if (pga > 1)
  {
    if (!convert(mux, pga, raw))
      return false;
    volts = raw * fsr[pga] / 32768.0f;
  }
  return true;
}

bool Meter::readDut(float &volts) { return read(0, volts); }
bool Meter::readRef(float &volts) { return read(3, volts); }
