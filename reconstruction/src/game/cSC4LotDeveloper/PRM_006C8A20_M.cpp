#include "cISC4Lot.h"
#include "cSC4LotDeveloper.h"

class cSC4LotRetainingWallOccupant
{
public:
	static void AddRetainingWallOccupant(cISC4Lot *lot, bool flag);      // 0x005E3070
	static void UpdateSurroundingRetainingWalls(cISC4Lot *lot);          // 0x005E3960
};

#pragma code_seg(".text$006C8A20")
void cSC4LotDeveloper::ClearLot(cISC4Lot *lot)
{
	int32_t cellX, cellZ;
	lot->GetLocation(cellX, cellZ);
	cSC4LotRetainingWallOccupant::AddRetainingWallOccupant(lot, false);
	RemoveLotFoundation(cellX, cellZ);
	UpdateSurroundingLotFoundations(lot);
	cSC4LotRetainingWallOccupant::UpdateSurroundingRetainingWalls(lot);
	lot->SetVerticesAreLocked(false);
	lot->SetState(1, 0, 0);
	lot->SetBuildingType(0);
	lot->SetLotConfiguration(0);
	SetEmptyLotBaseTexture(lot);
}
#pragma code_seg()
