#include "gzcom.h"
#include "cSC424HourClock.h"

#pragma code_seg(".text$00703D60")
bool cSC424HourClock::IsHiddenPaused() const
{
    return mHiddenPauseCount > 0;
}
#pragma code_seg()
