#include "SC4LoadSave.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cRZAutoRefCount.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B2A20")
bool cSC4TrafficNetworkMap::GetSurroundingRoads(std::vector<cISC4NetworkOccupant *> &roads, const SC4Rect<int32_t> &cells, int32_t searchDistance, int32_t excludedDistance, uint32_t networkFlags)
{
	SC4OccupantList found;
	cS3DVector3 minCorner, maxCorner;
	minCorner.x = (float)((cells.left - searchDistance) * 16);
	minCorner.z = (float)((cells.top - searchDistance) * 16);
	maxCorner.x = (float)((cells.right + searchDistance + 1) * 16);
	maxCorner.z = (float)((cells.bottom + searchDistance + 1) * 16);
	minCorner.y = -3.402823466e+38F;
	maxCorner.y = 3.402823466e+38F;
	if (occupantManager->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(found), &minCorner.x, &maxCorner.x, networkFilter, 0xffffffff))
	{
		roads.clear();
		for (SC4OccupantList::iterator it = found.begin(); it != found.end(); ++it)
		{
			cISC4Occupant *occupant = *it;
			cRZAutoRefCount<cISC4NetworkOccupant> road;
			if (occupant->QueryInterface(0xa821ef94, reinterpret_cast<void **>(&road)))
			{
				if (excludedDistance > 0)
				{
					SC4Rect<int32_t> occupied;
					occupant->GetBoundingCityCells(occupied);
					if (occupied.right > cells.left - excludedDistance && occupied.bottom > cells.top - excludedDistance && occupied.left < cells.right + excludedDistance && occupied.top < cells.bottom + excludedDistance)
						continue;
				}
				if (!road->HasAnyNetworkFlag(networkFlags) || !road->HasNetworkFlag(0x10000000))
					continue;
				road->AddRef();
				roads.push_back(road);
			}
		}
		occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(found));
		return roads.begin() != roads.end();
	}
	return false;
}
#pragma code_seg()
