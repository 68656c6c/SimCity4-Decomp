#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4LotDeveloper.h"
#include "cSC4TrafficNetworkMap.h"

extern cISC4City *DAT_00b43cec_004AEC70;
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68_004AEC70;
extern unsigned DAT_00b21ca0_004AEC70;
extern unsigned DAT_00b21c9c_004AEC70;
union FI745_004AEC70 { float f; int i; unsigned u; };
__forceinline int FtoI745_004AEC70(float f) { FI745_004AEC70 u; u.f = f + 12582912.0f; return u.i - 0x4B400000; }

#pragma code_seg(".text$004AEC70")
// Adds the building on the cell to the masks of the tile. If these have one of the chosen purposes and zones, what its people travel becomes the
// traffic of that side, 0xffff at most. True if there is a building.
bool cSC4TrafficNetworkMap::CheckCellOccupancy(int32_t x, int32_t z, uint8_t edge, TileInfo &tile)
{
	bool hasBuilding;
	cISC4Lot *lot;
	hasBuilding = false;
	if (x >= 0 && x < cellCountX && 0 <= z && z < cellCountZ)
	{
		lot = DAT_00b43cec_004AEC70->GetLotManager()->GetLot(x, z, false);
		if (lot != 0 && lot->IsInLivableState())
		{
			cISC4BuildingOccupant *building = lot->GetBuilding();
			if (building)
			{
				hasBuilding = true;
				cISC4BuildingOccupant::BuildingProfile &profile = building->GetBuildingProfile();
				switch (profile.wealth)
				{
				case 3:
					tile.wealthMask |= 4;
					break;
				case 2:
					tile.wealthMask |= 2;
					break;
				case 1:
					tile.wealthMask |= 1;
					break;
				}
				switch (profile.purpose)
				{
				case 1:
				{
					unsigned purposes = tile.purposeMask, zones = tile.zoneMask;
					purposes |= 1;
					tile.purposeMask = purposes;
					zones |= 1;
					tile.zoneMask = zones;
					break;
				}
				case 2:
				{
					unsigned purposes = tile.purposeMask, zones = tile.zoneMask;
					purposes |= 2;
					zones |= 2;
					tile.purposeMask = purposes;
					tile.zoneMask = zones;
					break;
				}
				case 3:
				{
					unsigned purposes = tile.purposeMask, zones = tile.zoneMask;
					zones |= 2;
					purposes |= 4;
					tile.purposeMask = purposes;
					tile.zoneMask = zones;
					break;
				}
				case 4:
				{
					unsigned purposes = tile.purposeMask, zones = tile.zoneMask;
					purposes |= 8;
					zones |= 2;
					tile.purposeMask = purposes;
					tile.zoneMask = zones;
					break;
				}
				case 5:
				{
					{
						unsigned purposes = tile.purposeMask | 0x10;
						tile.purposeMask = purposes;
					}
					tile.zoneMask |= 4;
					break;
				}
				case 6:
				{
					unsigned purposes = tile.purposeMask | 0x20;
					tile.purposeMask = purposes;
					tile.zoneMask |= 4;
					break;
				}
				case 7:
				{
					int purposes;
					purposes = tile.purposeMask | 0x40;
					tile.purposeMask = purposes;
					tile.zoneMask |= 4;
					break;
				}
				case 8:
				{
					unsigned purposes = tile.purposeMask | 0x80;
					tile.purposeMask = purposes;
					tile.zoneMask |= 4;
					break;
				}
				}
				if (profile.purpose != 0)
				{
					if ((tile.purposeMask & DAT_00b21ca0_004AEC70) && (tile.zoneMask & DAT_00b21c9c_004AEC70))
					{
						cISC4BuildingDevelopmentSimulator *simulator = DAT_00b43d68_004AEC70;
						int wealth = lot->GetOccupantWealth();
						int developerType = simulator->GetDeveloperType(profile.purpose, wealth);
						z = 0xffff;
						x = FtoI745_004AEC70((float)lot->GetTravelPopulation(developerType));
						tile.traffic[edge] = *(unsigned short *)(*(unsigned *)&x > 0xffff ? &z : &x);
					}
				}
			}
		}
		return hasBuilding;
	}
	else
	{
		return false;
	}
}
#pragma code_seg()
