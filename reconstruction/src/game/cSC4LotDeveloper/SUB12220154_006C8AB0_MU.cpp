#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4Lot.h"
#include "cS3DVector3.h"
#include "cSC4LotDeveloper.h"

class cSC4LotRetainingWallOccupant
{
public:
	static void AddRetainingWallOccupant(cISC4Lot *lot, bool flag);      // 0x005E3070
	static void UpdateSurroundingRetainingWalls(cISC4Lot *lot);          // 0x005E3960
};

#pragma code_seg(".text$006C8AB0")
bool cSC4LotDeveloper::AddLotFoundation(cISC4Lot *lot, uint32_t type, bool keepAltitude, bool levelTerrain, bool addWalls)
{
	cS3DVector3 position;
	lot->GetCenter(&position.x);
	SC4Rect<int32_t> area;
	lot->GetBoundingRect(area);
	int facing = lot->GetFacing();
	// (right and bottom belong to the rectangle here, hence + 1)
	float width = (float)(area.Width() * 16);
	float depth = (float)(area.Height() * 16);
	float lowest = GetLotFoundationBottomAltitude(lot);
	float highest = GetLowestOrHighestAreaAltitude(area, false, true);
	if (keepAltitude)
		position.y = lot->GetAltitude();
	else
	{
		float corners[4];
		GetCornerAltitudes(area, corners, true);
		position.y = PickLotFoundationAltitude(lot, lowest, highest, corners);
	}
	if (levelTerrain)
	{
		if (area.right - area.left > 1 && area.bottom - area.top > 1)
			LevelAreaInternalVertices(area, position.y - 0.5f, true, true, lot);
		LevelBorderingVertices(area, position.y, true, lot);
	}
	bool added = mBuildingDevelopmentSimulator->AddNewFoundationOccupant(type, 2, &position.x, width, depth, facing, lowest);
	lot->SetAltitude(position.y);
	unsigned flags = lot->GetFlags();
	lot->SetFlags((flags & ~4u) | 3);
	if (addWalls && position.y < highest)
	{
		cSC4LotRetainingWallOccupant::AddRetainingWallOccupant(lot, true);
		UpdateSurroundingLotFoundations(lot);
		cSC4LotRetainingWallOccupant::UpdateSurroundingRetainingWalls(lot);
	}
	return added;
}
#pragma code_seg()
