#pragma once
#include "Types.h"

namespace cable
{

  Wiring straightWiring(); // прямой кабель 1:1
  Report analyze(const Matrix &m, const Wiring &expected);
  const char *statusName(Status s);

} // namespace cable
