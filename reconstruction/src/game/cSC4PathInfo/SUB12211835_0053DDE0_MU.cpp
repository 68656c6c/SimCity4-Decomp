#include "cSC4PathInfo.h"

#pragma code_seg(".text$0053DDE0")
uint32_t cSC4PathInfo::GetUniquePathKey(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, int32_t lane) const
{
    uint32_t key = ((pathType << 8 | (uint8_t)lane) << 8 | entryEdge) << 8 | exitEdge;
    for (tPathMap::const_iterator it = paths.find(key); it != paths.end(); it = paths.find(key)) {
        if (lane >= 0x1a)
            break;
        ++lane;
        key = ((pathType << 8 | (uint8_t)lane) << 8 | entryEdge) << 8 | exitEdge;
    }
    return key;
}
#pragma code_seg()
