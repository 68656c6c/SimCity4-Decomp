#include "cSC4BuildingDevelopmentSimulator.h"

struct TypeNode_00697E30 { TypeNode_00697E30 *next; uint32_t buildingType; };
extern TypeNode_00697E30 **DAT_00b4854c;   // the buckets of mBuildingExemplarKeyMap
extern TypeNode_00697E30 **DAT_00b48550;   // their end

#pragma code_seg(".text$00697E30")
bool cSC4BuildingDevelopmentSimulator::IsBuildingTypeValid(uint32_t buildingType)
{
	TypeNode_00697E30 *node = DAT_00b4854c[buildingType % static_cast<uint32_t>(DAT_00b48550 - DAT_00b4854c)];
	for (; node && node->buildingType != buildingType; node = node->next) {}
	return node != 0;
}
#pragma code_seg()
