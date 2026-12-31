#include "cSC4PathInfo.h"

#pragma code_seg(".text$005428B0")
bool cSC4PathInfo::AddStop(const cS3DVector3 &position, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane, bool flipped)
{
    uint32_t key = (uint32_t)((flipped == 0 ? 1 : 2)) << 4 | pathType;
    key = key << 8 | lane;
    key = key << 8 | entryEdge;
    key = key << 8 | exitEdge;
    return AddPathPoint(position, key);
}
#pragma code_seg()
