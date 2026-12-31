#include "gzcom.h"
#include "cSC424HourClock.h"

#pragma code_seg(".text$00703D50")
bool cSC424HourClock::IsPaused() const
{
    return mPauseCount > 0;
}
#pragma code_seg()
