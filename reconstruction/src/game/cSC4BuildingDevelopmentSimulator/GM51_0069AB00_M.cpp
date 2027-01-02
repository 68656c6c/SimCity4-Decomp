#include "cSC4BuildingDevelopmentSimulator.h"

struct BuildingNameMap_0069AB00 { cIGZString *Find(const uint32_t *buildingType); };   // 0x004862F0
extern BuildingNameMap_0069AB00 DAT_00b4855c;   // mBuildingNameMap

#pragma code_seg(".text$0069AB00")
cIGZString *cSC4BuildingDevelopmentSimulator::GetBuildingName(uint32_t buildingType) const
{
	return DAT_00b4855c.Find(&buildingType);
}
#pragma code_seg()
