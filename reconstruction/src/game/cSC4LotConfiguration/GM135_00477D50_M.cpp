#include "cSC4LotConfiguration.h"

#pragma code_seg(".text$00477D50")
bool cSC4LotConfiguration::IsCompatibleWithWealthType(int32_t wealth) const
{
	return wealthTypes[wealth];
}
#pragma code_seg()
