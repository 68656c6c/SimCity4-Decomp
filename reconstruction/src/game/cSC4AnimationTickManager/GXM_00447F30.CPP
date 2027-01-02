#include "gzcom.h"

struct cSC424HourClock_00447F30
{
    uint8_t pad0[0x84];
    int32_t value;

    bool IsAnimationSystemPaused();
};

#pragma code_seg(".text$00447F30")
bool cSC424HourClock_00447F30::IsAnimationSystemPaused()
{
    return value > 0;
}
#pragma code_seg()
