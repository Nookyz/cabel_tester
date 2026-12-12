#include "FlexMonitor.h"

namespace cable
{

  void FlexMonitor::reset()
  {
    for (uint8_t i = 0; i < kWires; ++i)
      stats_[i] = FlexStats{0, 0, 0, false};
  }

  FlexEvent FlexMonitor::update(uint8_t wire, bool connected, uint32_t nowUs)
  {
    FlexStats &s = stats_[wire];
    if (!connected && !s.open)
    {
      s.open = true;
      s.startUs = nowUs;
      ++s.count;
      return FlexEvent::Opened;
    }
    if (s.open)
    {
      const uint32_t d = nowUs - s.startUs;
      if (d > s.maxUs)
        s.maxUs = d;
      if (connected)
      {
        s.open = false;
        return FlexEvent::Closed;
      }
    }
    return FlexEvent::None;
  }

} // namespace cable
