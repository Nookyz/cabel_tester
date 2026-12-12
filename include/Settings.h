#pragma once
#include <stdint.h>

namespace pins
{
  constexpr int8_t kAddrA[4] = {16, 17, 18, 19}; // S0..S3: MUX1, MUX2
  constexpr int8_t kAddrB[4] = {25, 26, 27, 14}; // S0..S3: MUX3, MUX4
  constexpr int8_t kEnable[4] = {4, 23, 32, 33}; // EN: MUX1..MUX4
  constexpr int8_t kDrive = 13;
  constexpr int8_t kSense = 34; // ADC1
  constexpr int8_t kSda = 21;
  constexpr int8_t kScl = 22;
  constexpr int8_t kBtnNext = 35;
  constexpr int8_t kBtnOk = 36;   // VP
  constexpr int8_t kBtnBack = 39; // VN
}

namespace params
{
  constexpr uint16_t kSenseThresholdMv = 250;
  constexpr uint16_t kSettleUs = 20;
  constexpr float kRefOhm = 100.0f;
  constexpr float kHighOhm = 5.0f;    // превышение над эталонным кабелем
  constexpr bool kUseButtons = false; // true только с подтяжками 10к
}
