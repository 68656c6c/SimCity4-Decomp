#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$006958B0")
cISC4GrowthDeveloper *cSC4BuildingDevelopmentSimulator::GetDeveloper(int32_t purpose, int32_t wealth) const
{
	return GetDeveloper(GetDeveloperType(purpose, wealth));
}
#pragma code_seg()
