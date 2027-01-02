#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficNetworkMap.h"
#include "cSC4TractDeveloper.h"

extern cISC4City *gCity;   // 0x00B43CEC

// side: 0 north, 1 east, 2 south, 3 west
__forceinline void CountNetworks(cISC4NetworkOccupant *occupant, cSC4TractDeveloper::CandidateLot *candidate, int32_t side)
{
	if (occupant->IsOfType(3) || occupant->IsOfType(11))
		candidate->streets[side]++;
	if (occupant->IsOfType(0) || occupant->IsOfType(10))
		candidate->roads[side]++;
	if (occupant->IsOfType(6))
		candidate->avenues[side]++;
	if (occupant->IsOfType(1))
		candidate->railroads[side]++;
}

#pragma code_seg(".text$00705040")
// Counts the cells around the candidate that have a network; for a subdivision, around the whole lot.
void cSC4TractDeveloper::FindNetworks(CandidateLot *candidate)
{
	cISC4TrafficNetworkMap *networkMap = gCity->GetTrafficNetwork();
	GetBoundingRect(candidate);
	SC4Rect<int32_t> bounds;
	if (candidate->action == CandidateLot::kSubdivide)
		candidate->lot->GetBoundingRect(bounds);
	else
		bounds = candidate->bounds;
	int32_t i;
	if (bounds.top > 0)
	{
		for (i = bounds.left; i <= bounds.right; i++)
		{
			int32_t z = bounds.top - 1;
			cISC4NetworkOccupant *occupant = networkMap->FindNetworkOccupant(i, z, 0xc4b, true);
			if (occupant)
				CountNetworks(occupant, candidate, 0);
		}
	}
	if (bounds.right < mCity->CellCountX() - 1)
	{
		for (i = bounds.top; i <= bounds.bottom; i++)
		{
			int32_t x = bounds.right + 1;
			cISC4NetworkOccupant *occupant = networkMap->FindNetworkOccupant(x, i, 0xc4b, true);
			if (occupant)
				CountNetworks(occupant, candidate, 1);
		}
	}
	if (bounds.bottom < mCity->CellCountZ() - 1)
	{
		for (i = bounds.left; i <= bounds.right; i++)
		{
			int32_t z = bounds.bottom + 1;
			cISC4NetworkOccupant *occupant = networkMap->FindNetworkOccupant(i, z, 0xc4b, true);
			if (occupant)
				CountNetworks(occupant, candidate, 2);
		}
	}
	if (bounds.left > 0)
	{
		for (i = bounds.top; i <= bounds.bottom; i++)
		{
			int32_t x = bounds.left - 1;
			cISC4NetworkOccupant *occupant = networkMap->FindNetworkOccupant(x, i, 0xc4b, true);
			if (occupant)
				CountNetworks(occupant, candidate, 3);
		}
	}
}
#pragma code_seg()
