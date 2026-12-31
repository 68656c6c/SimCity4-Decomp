#include "cSC4PathInfo.h"

#pragma code_seg(".text$00542880")
cISC4PathInfo::tPath *cSC4PathInfo::AddPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane)
{
    return NewPath((((pathType << 8 | lane) << 8 | entryEdge) << 8) | exitEdge);
}
#pragma code_seg()
