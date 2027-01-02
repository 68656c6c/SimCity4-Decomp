#include "gzcom.h"
#include "cSC424HourClock.h"

#pragma code_seg(".text$00825D60")
uint32_t cSC424HourClock::AddRef()
{
    return ++mRefCount;
}
#pragma code_seg()
