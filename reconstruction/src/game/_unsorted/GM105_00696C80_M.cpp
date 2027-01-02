#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00696C80")
cISC4GrowthDeveloper *cSC4BuildingDevelopmentSimulator::GetDeveloper(int32_t developerType) const
{
	tDeveloperMap::const_iterator it = developers.find(developerType);
	if (it != developers.end()) return it->second;
	return 0;
}
#pragma code_seg()
