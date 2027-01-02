#include <math.h>
#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISTESurfaceWater.h"
#include "cSC4Watercraft.h"
#include "SC4Rect.h"
#pragma intrinsic(fabs)

extern cISC4City *DAT_00b43cec_005687C0;
extern cISTESurfaceWater *DAT_00b43cf0_005687C0;

// 0..7: which axis is the longer one, then the signs of x and z
// codegen-only: plain inline tested (532 B with four calls); the original contains four expanded copies
__forceinline int32_t GetDirectionSector(const cS3DVector3 &direction)
{
	int32_t sector;
	float lengthX = fabs(direction.x);
	float lengthZ = fabs(direction.z);
	if (lengthX > lengthZ)
	{
		if (direction.x > 0.0f)
			sector = direction.z < 0.0f ? 0 : 1;
		else
			sector = direction.z < 0.0f ? 2 : 3;
	}
	else
	{
		if (direction.x > 0.0f)
			sector = direction.z < 0.0f ? 4 : 5;
		else
			sector = direction.z < 0.0f ? 6 : 7;
	}
	return sector;
}

#pragma code_seg(".text$005687C0")
// tests the four corners of the boat's cell rectangle and picks how the boat sinks from the first blocked one
bool cSC4Watercraft::Crash_InanimateCollisionDetection()
{
	SC4Rect<int32_t> cells;
	GetBoundingCityCells(cells);
	int32_t xs[4], zs[4];
	xs[0] = cells.left;
	zs[0] = cells.top;
	xs[1] = cells.left;
	zs[1] = cells.bottom;
	xs[2] = cells.right;
	zs[2] = cells.top;
	xs[3] = cells.right;
	zs[3] = cells.bottom;
	uint32_t corner = (uint32_t)-1;
	for (int32_t i = 0; i < 4; i++)
	{
		if (DAT_00b43cec_005687C0->GetLotManager()->GetLot(xs[i], zs[i], 0))
		{
			corner = i;
			break;
		}
	}
	if (!isNearDock && corner == (uint32_t)-1)
	{
		for (int32_t i = 0; i < 4; i++)
		{
			if (!DAT_00b43cf0_005687C0->IsNavigable(xs[i], zs[i], 0, 0))
			{
				corner = i;
				break;
			}
		}
	}
	if (corner != (uint32_t)-1)
	{
		switch (corner)
		{
		case 0:
			switch (GetDirectionSector(direction))
			{
			case 0:
				rollsToStarboard = false;
				sinksBowFirst = true;
				break;
			case 1:
				rollsToStarboard = false;
				sinksBowFirst = true;
				break;
			case 2:
				sinksBowFirst = false;
				rollsToStarboard = true;
				break;
			case 3:
				sinksBowFirst = false;
				rollsToStarboard = true;
				break;
			case 4:
				sinksBowFirst = false;
				rollsToStarboard = false;
				break;
			case 5:
				sinksBowFirst = true;
				rollsToStarboard = true;
				break;
			case 6:
				sinksBowFirst = false;
				rollsToStarboard = false;
				break;
			case 7:
				sinksBowFirst = true;
				rollsToStarboard = true;
				break;
			}
			break;
		case 1:
			switch (GetDirectionSector(direction))
			{
			case 0:
				sinksBowFirst = true;
				rollsToStarboard = true;
				break;
			case 1:
				sinksBowFirst = true;
				rollsToStarboard = true;
				break;
			case 2:
				sinksBowFirst = false;
				rollsToStarboard = false;
				break;
			case 3:
				sinksBowFirst = false;
				rollsToStarboard = false;
				break;
			case 4:
				rollsToStarboard = false;
				sinksBowFirst = true;
				break;
			case 5:
				sinksBowFirst = false;
				rollsToStarboard = true;
				break;
			case 6:
				rollsToStarboard = false;
				sinksBowFirst = true;
				break;
			case 7:
				sinksBowFirst = false;
				rollsToStarboard = true;
				break;
			}
			break;
		case 2:
			switch (GetDirectionSector(direction))
			{
			case 0:
				sinksBowFirst = false;
				rollsToStarboard = false;
				break;
			case 1:
				sinksBowFirst = false;
				rollsToStarboard = false;
				break;
			case 2:
				sinksBowFirst = true;
				rollsToStarboard = true;
				break;
			case 3:
				sinksBowFirst = true;
				rollsToStarboard = true;
				break;
			// sectors 4 and 6 have the same result as 2 and 3 of corner 0, but the original keeps a second copy of these
			// two stores (0x00568A49 next to 0x00568AE1), so they were written differently here.
			case 4:
				rollsToStarboard = true;
				sinksBowFirst = false;
				break;
			case 5:
				rollsToStarboard = false;
				sinksBowFirst = true;
				break;
			case 6:
				rollsToStarboard = true;
				sinksBowFirst = false;
				break;
			case 7:
				rollsToStarboard = false;
				sinksBowFirst = true;
				break;
			}
			break;
		case 3:
			switch (GetDirectionSector(direction))
			{
			case 0:
				sinksBowFirst = false;
				rollsToStarboard = true;
				break;
			case 1:
				sinksBowFirst = false;
				rollsToStarboard = true;
				break;
			case 2:
				rollsToStarboard = false;
				sinksBowFirst = true;
				break;
			case 3:
				rollsToStarboard = false;
				sinksBowFirst = true;
				break;
			case 4:
				sinksBowFirst = true;
				rollsToStarboard = true;
				break;
			case 5:
				sinksBowFirst = false;
				rollsToStarboard = false;
				break;
			case 6:
				sinksBowFirst = true;
				rollsToStarboard = true;
				break;
			case 7:
				sinksBowFirst = false;
				rollsToStarboard = false;
				break;
			}
			break;
		}
		return true;
	}
	return false;
}
#pragma code_seg()
