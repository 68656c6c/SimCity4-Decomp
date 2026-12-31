#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053CFF0")
const cISC4PathInfo::tPathPoints *cSC4PathInfo::GetPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane, float *length) const
{
	return GetPath((((pathType << 8) | lane) << 8 | entryEdge) << 8 | exitEdge, length);
}
#pragma code_seg()
