#include "cSC4LotConfiguration.h"

#pragma code_seg(".text$00477D00")
bool cSC4LotConfiguration::IsCompatibleWithZoneType(int32_t zone) const
{
	return zoneTypes[zone];
}
#pragma code_seg()
