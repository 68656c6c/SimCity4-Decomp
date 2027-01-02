#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00698D60")
int32_t cSC4BuildingDevelopmentSimulator::GetDeveloperType(int32_t purpose, int32_t wealth) const
{
	return GetDeveloperType_Static(purpose, wealth);
}
#pragma code_seg()
