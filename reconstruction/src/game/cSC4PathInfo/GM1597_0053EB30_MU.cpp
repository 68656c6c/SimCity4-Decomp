#include "cSC4PathInfo.h"
union uPathKey_0053EB30 { uint32_t value; struct { uint32_t edges : 16; uint32_t lane : 8; uint32_t type : 8; } parts; };

#pragma code_seg(".text$0053EB30")
int32_t cSC4PathInfo::GetHighestLane(int32_t, uint8_t, uint8_t)
{
    int highest = 0;
    tPathMap::iterator it;
    for (it = paths.begin(); it != paths.end(); ++it) {
        uPathKey_0053EB30 key;
        key.value = (*it).first;
        int lane = key.parts.lane;
        if (highest < lane)
            highest = lane;
    }
    return highest;
}
#pragma code_seg()

