#include "cISC4City.h"
#include "SC4Rect.h"
#include "cISC4Occupant.h"
#include "cISC4NetworkOccupant.h"
extern cISC4City *DAT_00b43cec_004AFCE0;   // 0xB43CEC

// field widths as 0x004AEC70 writes them
struct tRoadNeighborInfo_004AFCE0
{
	char pad_0x00[0x20];
	uint32_t networkMask;                                 // +0x20
	uint32_t rotationMask;                                // +0x24
	uint32_t typeMask;                                    // +0x28
	uint16_t traffic[4];                                  // +0x2c, one per side
};

class cSC4TrafficNetworkMap_004AFCE0
{
public:
	bool AddNeighborInfo_004AFCE0(int x, int z, uint8_t side, tRoadNeighborInfo_004AFCE0 *info);   // 0x004AEC70
	void UpdateRoadNeighborInfo(cISC4NetworkOccupant *occupant, tRoadNeighborInfo_004AFCE0 *info);
};

#pragma code_seg(".text$004AFCE0")
void cSC4TrafficNetworkMap_004AFCE0::UpdateRoadNeighborInfo(cISC4NetworkOccupant *occupant, tRoadNeighborInfo_004AFCE0 *info)
{
	info->networkMask = 0;
	info->rotationMask = 0;
	info->typeMask = 0;
	for (int side = 0; side < 4; ++side)
		info->traffic[side] = 0;

	SC4Rect<int32_t> cells;
	occupant->AsOccupant()->GetBoundingCityCells(cells);
	if (DAT_00b43cec_004AFCE0->GetLotManager())
	{
		bool found;
		int x, z;
		// up to three cells away on each side
		found = false;
		for (z = cells.top; z <= cells.bottom && !found; ++z)
			for (x = cells.left - 1; x >= cells.left - 3 && !found; --x)
				found = AddNeighborInfo_004AFCE0(x, z, 0, info);
		found = false;
		for (z = cells.top; z <= cells.bottom && !found; ++z)
			for (x = cells.right + 1; x <= cells.right + 3 && !found; ++x)
				found = AddNeighborInfo_004AFCE0(x, z, 2, info);
		// the binary tests z <= top - 3 here (0x004AFDDA), so this loop never runs
		found = false;
		for (x = cells.left; x <= cells.right && !found; ++x)
			for (z = cells.top - 1; z <= cells.top - 3 && !found; --z)
				found = AddNeighborInfo_004AFCE0(x, z, 1, info);
		found = false;
		for (x = cells.left; x <= cells.right && !found; ++x)
			for (z = cells.bottom + 1; z <= cells.bottom + 3 && !found; ++z)
				found = AddNeighborInfo_004AFCE0(x, z, 3, info);
	}
}
#pragma code_seg()
