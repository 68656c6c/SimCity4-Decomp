#include "SC4LoadSave.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cSC4TrafficNetworkMap.h"

extern cISC4City *g_004B2D10_B43CEC_004B2D10;

#pragma code_seg(".text$004B2D10")
// The pieces of road around the lot of the occupant, or around the occupant itself when it has no lot.
bool cSC4TrafficNetworkMap::GetSurroundingRoads(std::vector<cISC4NetworkOccupant *> &roads, cISC4Occupant *occupant, int32_t searchDistance, int32_t excludedDistance, uint32_t networkFlags)
{
	SC4OccupantList unused;
	SC4Rect<int32_t> cells;
	cISC4Lot *lot = g_004B2D10_B43CEC_004B2D10->GetLotManager()->GetOccupantLot(occupant);
	if (lot)
		lot->GetBoundingRect(cells);
	else
		occupant->GetBoundingCityCells(cells);
	return GetSurroundingRoads(roads, cells, searchDistance, excludedDistance, networkFlags);
}
#pragma code_seg()
