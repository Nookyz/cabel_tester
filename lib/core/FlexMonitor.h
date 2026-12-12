#pragma once
#include "Types.h"

namespace cable
{

  struct FlexStats
  {
    uint32_t count;
    uint32_t maxUs;
    uint32_t startUs;
    bool open;
  };

  enum class FlexEvent : uint8_t
  {
    None,
    Opened,
    Closed
  };

  class FlexMonitor
  {
  public:
    FlexMonitor() { reset(); }
    void reset();
    FlexEvent update(uint8_t wire, bool connected, uint32_t nowUs);
    const FlexStats &stats(uint8_t wire) const { return stats_[wire]; }

  private:
    FlexStats stats_[kWires];
  };

} // namespace cable
