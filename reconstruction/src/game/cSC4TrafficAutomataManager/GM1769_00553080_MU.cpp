#include "cSC4TrafficAutomataManager.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4NetworkOccupant.h"

extern cISC4City *DAT_00b43cec;
extern cISC4LotManager *DAT_00b43d08;

#pragma code_seg(".text$00553080")
inline bool IsSubwayGroup(uint32_t group) { return group == 0x4208 || group == 0x4217; }
inline float GetCityWidth(cISC4City *city) { return city->CellWidthX() * (float)city->CellCountX(); }

// A point on a road near the lot at the center, between the two distances from it.
bool cSC4TrafficAutomataManager::GetRandomCreationPoint(uint32_t group, const cS3DVector3 &center, float minRadius, float maxRadius, cS3DVector3 &point, uint32_t flags, cS3DVector3 *direction)
{
	if (!(flags & 0x22000))
	{
		if (CanCreateGroup(group))
		{
			bool found = false;
			uint32_t networkFlags;
			if (IsSubwayGroup(group))
				networkFlags = 0x80;
			else if (IsElevatedTrainGroup(group))
				networkFlags = 0x100;
			else if (IsMonorailGroup(group))
				networkFlags = 0x200;
			else
				networkFlags = IsTrainGroup(group) ? 2 : 0xc49;
			{   // the block was here before: without it cellX and cellZ get other places on the stack
				int32_t cellX, cellZ;
				DAT_00b43cec->PositionToCell(center.x, center.z, cellX, cellZ);
				SC4Rect<int32_t> cells;
				cISC4Lot *lot;
				if (DAT_00b43d08 && (lot = DAT_00b43d08->GetLot(cellX, cellZ, false)) != 0)
					lot->GetBoundingRect(cells);
				else
				{
					cells.right = cellX;
					cells.left = cellX;
					cells.bottom = cellZ;
					cells.top = cellZ;
				}
				float cityWidth = GetCityWidth(DAT_00b43cec);
				maxRadius = maxRadius < minRadius ? minRadius : (maxRadius > cityWidth ? cityWidth : maxRadius);
				std::vector<cISC4NetworkOccupant *> roads;
				if (trafficNetwork->GetSurroundingRoads(roads, cells, (int32_t)(maxRadius * 0.0625f), (int32_t)(minRadius * 0.0625f), networkFlags))
				{
					cISC4NetworkOccupant *road = roads[random.RandomUint32Uniform(roads.size())];
					if (road)
					{
						uint32_t roadX, roadZ;
						road->GetOccupiedCell(roadX, roadZ);
						DAT_00b43cec->CellCenterToPosition(roadX, roadZ, point.x, point.z);
						point.y = road->GetAltitude(point.x, point.z);
						found = true;
					}
					for (std::vector<cISC4NetworkOccupant *>::iterator it = roads.begin(); it != roads.end(); it++)
						(*it)->Release();
					roads.clear();
				}
			}
			return found;
		}
		return false;
	}
	return cSC4AutomataManager::GetRandomCreationPoint(group, center, minRadius, maxRadius, point, flags, 0);
}
#pragma code_seg()
