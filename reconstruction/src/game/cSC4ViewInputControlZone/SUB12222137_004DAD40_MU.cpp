#include <set>
#include "cRZAutoRefCount.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4Lot.h"
#include "cISC4Occupant.h"
#include "cISC4ZoneDeveloper.h"
#include "SC4CellRegion.h"

extern cISC4ZoneDeveloper *gZoneDeveloper;   // 0x00B43DB0

class cSC4ViewInputControlZone_004DAD40
{
public:
	char pad_0x00[0x3c];               // TODO(layout): base class
	int32_t mZoneType;                 // +0x3c
	char pad_0x40[0x44];               // TODO(layout): not used here
	std::set<cRZAutoRefCount<cISC4Lot> > mHighlightedLots;   // +0x84
	void ClearHighlights();
};
#pragma code_seg(".text$004DAD40")
void cSC4ViewInputControlZone_004DAD40::ClearHighlights()
{
	for (std::set<cRZAutoRefCount<cISC4Lot> >::iterator it = mHighlightedLots.begin(); it != mHighlightedLots.end(); ++it)
	{
		cISC4BuildingOccupant *occupant = it->p->GetBuilding();
		if (occupant)
			occupant->AsOccupant()->SetHighlight(0, 0);
	}
	mHighlightedLots.clear();
	SC4CellRegion<int32_t> region(SC4Rect<int32_t>(0, 0, 0, 0), false);
	gZoneDeveloper->HighlightParcels(region, mZoneType, 0, 0);
}
#pragma code_seg()
