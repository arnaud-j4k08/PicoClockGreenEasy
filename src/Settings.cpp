#include "Settings.h"
#include "PicoClockHw/Flash.h"
#include "Utils/Trace.h"

#include <cstddef>

Settings::Settings()
{
    static_assert(offsetof(Settings::Values, secondBlink) >= 104,
              "secondBlink must be located after the data saved by older versions");

    Flash::attach(reinterpret_cast<uint8_t *>(&m_values), sizeof(m_values));
    Flash::read();

    TRACE << "countdownStartSec" << m_values.countdownStartSec;
}

Settings::Values &Settings::modify()
{
    Flash::scheduleWrite();

    return m_values;
}