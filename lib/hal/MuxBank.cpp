#include "MuxBank.h"
#include "Settings.h"

static void output(int pin, int level)
{
  digitalWrite(pin, level);
  pinMode(pin, OUTPUT);
  digitalWrite(pin, level);
}

static void setAddress(const int8_t *lines, int channel)
{
  for (int bit = 0; bit < 4; ++bit)
    digitalWrite(lines[bit], (channel >> bit) & 1);
}

void MuxBank::begin()
{
  for (int i = 0; i < 4; ++i)
    output(pins::kEnable[i], HIGH); // всё выключено
  output(pins::kDrive, LOW);
  for (int i = 0; i < 4; ++i)
  {
    output(pins::kAddrA[i], LOW);
    output(pins::kAddrB[i], LOW);
  }
}

void MuxBank::off()
{
  digitalWrite(pins::kDrive, LOW);
  for (int i = 0; i < 4; ++i)
    digitalWrite(pins::kEnable[i], HIGH);
}

void MuxBank::select(int a, int b)
{
  off();
  if (a >= 0)
    setAddress(pins::kAddrA, a % 16);
  if (b >= 0)
    setAddress(pins::kAddrB, b % 16);
  if (a >= 0)
    digitalWrite(pins::kEnable[a / 16], LOW);
  if (b >= 0)
    digitalWrite(pins::kEnable[2 + b / 16], LOW);
}

void MuxBank::drive(bool on) { digitalWrite(pins::kDrive, on ? HIGH : LOW); }
