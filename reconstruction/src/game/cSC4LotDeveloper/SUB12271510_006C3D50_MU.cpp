#include "cIGZVariant.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4Lot.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4LotDeveloper.h"

#pragma code_seg(".text$006C3D50")
bool cSC4LotDeveloper::ReoccupyBuilding(cISC4Lot *lot, int32_t developerType)
{
	uint32_t buildingType = lot->GetBuildingType(false);
	const cISC4BuildingOccupant::BuildingProfile &profile = mBuildingDevelopmentSimulator->GetBuildingProfile(buildingType);
	int32_t wealth = mBuildingDevelopmentSimulator->GetWealth(developerType);
	int32_t wealthDrop = profile.wealth - wealth;
	uint32_t condition;
	const cISCProperty *property = lot->AsPropertyHolder()->GetProperty(0xe999b11f);
	if (property && const_cast<cIGZVariant *>(property->GetPropertyValue())->AsUint32() != 0)
		condition = 1;
	else
		condition = 0;
	switch (wealthDrop)
	{
	case 1:
		condition = 2;
		break;
	case 2:
		condition = 3;
		break;
	}
	lot->SetState(3, wealth, 0);
	lot->SetCondition(condition);
	uint16_t capacity = lot->GetAvailableCapacity(developerType, false);
	return lot->SetPopulation(developerType, capacity);
}
#pragma code_seg()
