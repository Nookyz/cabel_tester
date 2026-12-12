#pragma once
#include <Arduino.h>

class Meter
{
public:
  void begin(); // после Wire.begin()
  bool hasAds() const { return ads_; }
  bool connected();           // есть ли ток в SIG_B
  bool readDut(float &volts); // ADS1115 A0-A1
  bool readRef(float &volts); // ADS1115 A2-A3

private:
  bool read(uint8_t mux, float &volts);
  bool convert(uint8_t mux, uint8_t pga, int16_t &raw);
  bool ads_ = false;
};
