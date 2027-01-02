#include "cISC4BuildingOccupant.h"
#include "cISC4LotDeveloper.h"
#include "cISC4Occupant.h"
#include "cS3DVector3.h"
#include "SC4Rect.h"
#include "cSC4BuildingDevelopmentSimulator.h"

class cSC4BuildingOccupant_00698DE0 : public cISC4BuildingOccupant, public cISC4Occupant   // cSC4BuildingOccupant
{
public:
	cSC4BuildingOccupant_00698DE0 *Construct();   // 0x00458E90
	uint8_t pad_0x08[0x54];
};
void *AllocateBuildingOccupant_00698DE0(size_t size);   // 0x00458A60

#pragma code_seg(".text$00698DE0")
cISC4BuildingOccupant *cSC4BuildingDevelopmentSimulator::AddNewBuildingOccupant(uint32_t buildingType, float *position, int32_t orientation)
{
	cS3DVector3 topLeft;
	cS3DVector3 bottomRight;
	cISC4BuildingOccupant *added = 0;
	if (IsBuildingTypeValid(buildingType)) {
		if (LocationIsOKForNewBuilding(buildingType, position[0], position[2])) {
			void *memory = AllocateBuildingOccupant_00698DE0(sizeof(cSC4BuildingOccupant_00698DE0));
			cSC4BuildingOccupant_00698DE0 *created = memory ? static_cast<cSC4BuildingOccupant_00698DE0 *>(memory)->Construct() : 0;
			cISC4BuildingOccupant *building = created;
			building->AddRef();
			building->SetBuildingType(buildingType);
			if (LoadBuildingProperties(building, buildingType)) {
				cISC4Occupant &occupant = *created;
				occupant.GetBoundingBox(&topLeft, &bottomRight);
				if (orientation == 1 || orientation == 3) {
					float swapped = topLeft.x;
					topLeft.x = topLeft.z;
					topLeft.z = swapped;
					swapped = bottomRight.x;
					bottomRight.x = bottomRight.z;
					bottomRight.z = swapped;
				}
				building->SetBoundingBox(&topLeft.x, &bottomRight.x);
				if (position[1] < 0.0f) {
					SC4Rect<float> area(topLeft.x, topLeft.z, bottomRight.x, bottomRight.z);
					position[1] = lotDeveloper->GetLowestOrHighestAreaAltitude(area, false, true);
				}
				occupant.SetPosition(reinterpret_cast<cS3DVector3 *>(position));
				building->SetOrientation(orientation);
				occupant.Init();
				if (AddNewBuildingOccupant(building))
					added = building;
			}
			building->Release();
		}
	}
	return added;
}
#pragma code_seg()
