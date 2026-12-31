#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053D030")
float cSC4PathInfo::GetPathLength(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane) const
{
    return GetPathLength((((pathType << 8) | lane) << 8 | entryEdge) << 8 | exitEdge);
}
#pragma code_seg()
