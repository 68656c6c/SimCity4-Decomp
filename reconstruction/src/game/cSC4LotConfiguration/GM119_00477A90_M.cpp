#include "cSC4LotConfiguration.h"

#pragma code_seg(".text$00477A90")
bool cSC4LotConfiguration::BelongsToFamily(uint32_t family) const
{
	for (int i = 0; i < familyIDs.end() - familyIDs.begin(); i++)
		if (familyIDs[i] == family)
			return true;
	return false;
}
#pragma code_seg()
