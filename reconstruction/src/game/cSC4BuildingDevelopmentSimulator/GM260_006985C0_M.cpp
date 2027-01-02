#include <hash_map>
#include "cSC4BuildingDevelopmentSimulator.h"

struct BuildingProfile_006985C0 { double words[1]; };   // only its address is used
extern char DAT_00b48584[];   // mBuildingProfileMap

#pragma code_seg(".text$006985C0")
cISC4BuildingOccupant::BuildingProfile *cSC4BuildingDevelopmentSimulator::GetBuildingProfilePtr(uint32_t buildingType) const
{
	typedef std::hash_map<unsigned, BuildingProfile_006985C0> tBuildingProfileMap;
	tBuildingProfileMap &profiles = *reinterpret_cast<tBuildingProfileMap *>(DAT_00b48584);
	tBuildingProfileMap::iterator it = profiles.find(buildingType);
	if (it != profiles.end()) return reinterpret_cast<cISC4BuildingOccupant::BuildingProfile *>(&it->second);
	return 0;
}
#pragma code_seg()
