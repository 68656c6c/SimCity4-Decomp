#include <math.h>
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4City.h"
#include "cSC4MySim.h"

extern cISC4City *gCity;   // 0x00B43CEC

#pragma code_seg(".text$00426AE0")
// The distance from the residence to the nearest building of this type in the list of special buildings, -1 when there is none.
int32_t cSC4MySim::DistanceToClosestSpecial(uint32_t buildingType)
{
	uint32_t closest = 0xffffffff;
	std::list<cISC4Occupant *> *buildings = static_cast<std::list<cISC4Occupant *> *>(gCity->GetBuildingDevelopmentSimulator()->GetSpecialBuildings());
	for (std::list<cISC4Occupant *>::iterator it = buildings->begin(); it != buildings->end(); ++it)
	{
		cISC4Occupant *occupant = *it;
		cRZAutoRefCount<cISC4BuildingOccupant> building;
		if (occupant->QueryInterface(0x87dda3a9, building.AsPPVoid()) && building->GetBuildingType() == buildingType)
		{
			cS3DVector3 position;
			occupant->GetPosition(&position);
			float dx = mResidencePosition.x - position.x, dz = mResidencePosition.z - position.z;
			uint32_t distance = (uint32_t)sqrt(dx * dx + dz * dz);
			if (distance < closest)
				closest = distance;
		}
	}
	return closest;
}
#pragma code_seg()
