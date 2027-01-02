#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00696CC0")
int32_t cSC4BuildingDevelopmentSimulator::GetDayOfLastSuccessfulBuild(int32_t developerType) const
{
	std::map<long, long>::const_iterator it = lastBuildDays.find(reinterpret_cast<const long &>(developerType));
	if (it != lastBuildDays.end())
		return (*it).second;
	return 0;
}
#pragma code_seg()
