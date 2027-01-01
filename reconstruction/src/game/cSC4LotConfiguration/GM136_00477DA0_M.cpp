#include "cSC4LotConfiguration.h"

#pragma code_seg(".text$00477DA0")
bool cSC4LotConfiguration::IsCompatibleWithPurposeType(int32_t purpose) const
{
	return purposeTypes[purpose];
}
#pragma code_seg()
