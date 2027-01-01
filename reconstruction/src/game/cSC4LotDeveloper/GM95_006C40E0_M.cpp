#include "cISC4BuildingOccupant.h"
#include "cISC4LotConfiguration.h"
#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4LotConfigurationObject.h"
#include "cSC4LotDeveloper.h"

namespace cSCPropertyHelp { bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t id, uint32_t &value); }   // 0x005FD480

#pragma code_seg(".text$006C40E0")
// The foundation comes from the lot configuration, else from the building's own properties, else it is the default.
bool cSC4LotDeveloper::AddBuildingFoundation(cISC4BuildingOccupant *building, cISC4LotConfiguration *configuration)
{
	uint32_t foundationType = mDefaultFoundation.building;
	cSC4LotConfigurationObject *object = configuration->GetPrimaryBuildingConfigurationObject();
	if (object && object->id)
		foundationType = object->id;
	else
	{
		const cISCPropertyHolder *properties = building->AsOccupant()->AsPropertyHolder();
		cSCPropertyHelp::GetPropertyValue(properties, 0x88fcd877, foundationType);
	}
	if (foundationType != 0)
		return AddBuildingFoundation(building, foundationType);
	return false;
}
#pragma code_seg()
