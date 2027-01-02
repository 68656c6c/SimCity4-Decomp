#include <algorithm>
#include <list>
#include <new>
#include <vector>
#include "gzcom.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantFilter.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_006D7960;

struct cCellPoint_006D7960
{
	int32_t x, z;
};
class cISC4OccupantManager_006D7960
{
public:
	virtual void vfn_0x00_006D7960(); virtual void vfn_0x04_006D7960(); virtual void vfn_0x08_006D7960(); virtual void vfn_0x0C_006D7960();
	virtual void vfn_0x10_006D7960(); virtual void vfn_0x14_006D7960(); virtual void vfn_0x18_006D7960(); virtual void vfn_0x1C_006D7960();
	virtual void vfn_0x20_006D7960(); virtual void vfn_0x24_006D7960(); virtual void vfn_0x28_006D7960(); virtual void vfn_0x2C_006D7960();
	virtual void vfn_0x30_006D7960(); virtual void vfn_0x34_006D7960(); virtual void vfn_0x38_006D7960(); virtual void vfn_0x3C_006D7960();
	virtual void vfn_0x40_006D7960(); virtual void vfn_0x44_006D7960(); virtual void vfn_0x48_006D7960(); virtual void vfn_0x4C_006D7960();
	virtual void vfn_0x50_006D7960(); virtual void vfn_0x54_006D7960(); virtual void vfn_0x58_006D7960(); virtual void vfn_0x5C_006D7960();
	virtual void vfn_0x60_006D7960(); virtual void vfn_0x64_006D7960(); virtual void vfn_0x68_006D7960(); virtual void vfn_0x6C_006D7960();
	virtual void vfn_0x70_006D7960(); virtual void vfn_0x74_006D7960(); virtual void vfn_0x78_006D7960(); virtual void vfn_0x7C_006D7960();
	virtual void vfn_0x80_006D7960(); virtual void vfn_0x84_006D7960(); virtual void vfn_0x88_006D7960(); virtual void vfn_0x8C_006D7960();
	virtual void vfn_0x90_006D7960(); virtual void vfn_0x94_006D7960(); virtual void vfn_0x98_006D7960(); virtual void vfn_0x9C_006D7960();
	virtual bool GetOccupants(OccupantList_006D7960 &occupants, const cCellPoint_006D7960 &min, const cCellPoint_006D7960 &max, int32_t unknown, int32_t limit);   // +0xa0
	virtual void vfn_0xA4_006D7960(); virtual void vfn_0xA8_006D7960(); virtual void vfn_0xAC_006D7960(); virtual void vfn_0xB0_006D7960();
	virtual void vfn_0xB4_006D7960(); virtual void vfn_0xB8_006D7960(); virtual void vfn_0xBC_006D7960();
	virtual void ReleaseOccupantList_006D7960(OccupantList_006D7960 &occupants);         // +0xc0
};
extern cISC4OccupantManager_006D7960 *gOccupantManager_006D7960;                         // 0xB43D0C

extern cISC4LotManager *gLotManager_006D7960;   // 0x00B43D08

extern const int32_t gNeighborX_006D7960[4];   // 0x00AB20D8
extern const int32_t gNeighborZ_006D7960[4];   // 0x00AB20E8

// Tells whether a path may end at this cell and stores where it ends and how many trips it can carry.
#pragma code_seg(".text$006D7960")
bool cSC4PathFinder::AtGoal(int32_t x, int32_t z, int32_t travelType, bool isBlocked)
{
	switch (destinationFilter)
	{
	case kDestinationStandard:   // a lot or neighbor connection with room for more trips
		if (!IsInCity(x, z) && !startRect.Contains(x, z) && !excludedRect.Contains(x, z))
		{
			uint8_t &cell = trafficSimulator->destinationFlags[x + 1][z + 1];
			cISCPropertyHolder *connection = trafficSimulator->GetNeighborPoolPropertyHolder(travelType, x, z);
			if (connection)
			{
				for (int32_t wealth = 0; wealth < 4; wealth++)
				{
					uint8_t flag = 1 << wealth;
					if (destinationFlags & cell & flag)
					{
						if (CheckDestinationCapacity(connection, wealth))
						{
							endCellX = x;
							endCellZ = z;
							return true;
						}
						cell &= ~flag;
					}
				}
			}
			return false;
		}
		if (isBlocked)
			return false;
		for (int32_t i = 0; i < 4; i++)
		{
			int32_t nextX = gNeighborX_006D7960[i] + x;
			int32_t nextZ = gNeighborZ_006D7960[i] + z;
			if (IsInCity(nextX, nextZ)
				&& !startRect.Contains(nextX, nextZ))
			{
				uint8_t cellFlags = trafficSimulator->destinationFlags[nextX + 1][nextZ + 1];
				if (cellFlags & destinationFlags)
				{
					cISC4Lot *lot = gLotManager_006D7960->GetLot(nextX, nextZ, 0);
					if (lot)
					{
						cISCPropertyHolder *holder = lot->AsPropertyHolder();
						for (int32_t wealth = 0; wealth < 4; wealth++)
						{
							uint8_t flag = 1 << wealth;
							if (destinationFlags & flag & cellFlags)
							{
								if (CheckDestinationCapacity(holder, wealth))
								{
									endCellX = nextX;
									endCellZ = nextZ;
									return true;
								}
								SC4Rect<int32_t> cells;
								lot->GetBoundingRect(cells);
								for (int32_t cellX = cells.left; cellX <= cells.right; cellX++)
									for (int32_t cellZ = cells.top; cellZ <= cells.bottom; cellZ++)
										trafficSimulator->destinationFlags[cellX + 1][cellZ + 1] &= ~flag;
								if (trafficSimulator->destinationCounts[wealth] > 0)
									trafficSimulator->destinationCounts[wealth]--;
							}
						}
					}
				}
			}
		}
		return false;

	case kDestinationRect:   // the target rectangle
		if (endRect.Contains(x, z) && (!isBlocked || !IsInCity(x, z)))
		{
			endCellX = x;
			endCellZ = z;
			trafficArrived = trafficDensity;
			return true;
		}
		if (!IsInCity(endRect.left, endRect.top))
			return false;
		for (int32_t i = 0; i < 4; i++)
		{
			int32_t nextX = gNeighborX_006D7960[i] + x;
			int32_t nextZ = gNeighborZ_006D7960[i] + z;
			if (endRect.Contains(nextX, nextZ)
				&& (!isBlocked || !IsInCity(nextX, nextZ)))
			{
				trafficArrived = trafficDensity;
				endCellX = nextX;
				endCellZ = nextZ;
				return true;
			}
		}
		return false;

	case kDestinationOccupant:   // an occupant that the filter accepts, at most one cell away
		{
			OccupantList_006D7960 occupants;
			cCellPoint_006D7960 low, high;
			low.x = std::max<int>(x - 1, 0);
			low.z = std::max<int>(z - 1, 0);
			high.x = std::min<int>(x + 1, cellCountX - 1);
			high.z = std::min<int>(z + 1, cellCountZ - 1);
			gOccupantManager_006D7960->GetOccupants(occupants, low, high, 0, -1);
			bool found = false;
			for (OccupantList_006D7960::iterator it = occupants.begin(); it != occupants.end(); ++it)
			{
				cISC4Occupant *occupant = *it;
				if (occupantFilter->IsOccupantIncluded(occupant))
				{
					trafficArrived = trafficDensity;
					found = true;
				}
				occupant->Release();
			}
			return found;
		}

	case 4:
		return false;
	}
	return false;
}
#pragma code_seg()
