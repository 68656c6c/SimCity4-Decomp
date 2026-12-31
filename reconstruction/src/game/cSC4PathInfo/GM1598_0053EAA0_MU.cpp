#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053EAA0")
int32_t cSC4PathInfo::GetLaneCount(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) const
{
    int key = ((pathType << 16 | entryEdge) << 8) | exitEdge;
    int count = 0;
    tPathMap::const_iterator it;
    for (it = paths.begin(); it != paths.end(); ++it) {
        if (((*it).first & 0xff00ffff) == key)
            ++count;
    }
    return count;
}
#pragma code_seg()

