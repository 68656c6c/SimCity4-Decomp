#include "cSC4EffectsManager.h"
#include <list>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISCPropertyHolder.h"
#include "SC4Point.h"

extern cISC4OccupantManager *DAT_00b43d0c;

struct cInterface_0058E260   // without a constructor: the next function gives p its first value
{
	cIGZUnknown *p;
	~cInterface_0058E260() { if (p) p->Release(); }
};
cRZAutoRefCount<cIGZUnknown> *GetInterface_0058E260(cRZAutoRefCount<cIGZUnknown> *out, cISC4Occupant *occupant, unsigned iid, int);
bool GetPropertyBool_0058E260(cISCPropertyHolder *properties, unsigned id, bool *value);

#pragma code_seg(".text$0058E260")
// Whether the height of an occupant goes into the effect maps. It must have one of the properties 0x27812820 to 0x27812824 and not 0x029244DB, and
// be a building or have 0x8A5E5DB8 set to true. Our name.
static bool IsTrackedOccupant(cISC4Occupant *occupant)
{
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	if (!properties)
		return false;
	if (properties->HasProperty(0x29244db))
		return false;
	if (!properties->HasProperty(0x27812821) && !properties->HasProperty(0x27812820) && !properties->HasProperty(0x27812822)
		&& !properties->HasProperty(0x27812823) && !properties->HasProperty(0x27812824))
		return false;
	bool isBuilding;
	{
		cInterface_0058E260 building;
		isBuilding = GetInterface_0058E260(reinterpret_cast<cRZAutoRefCount<cIGZUnknown> *>(&building), occupant, 0x87dda3a9, 0)->p != 0;
	}
	bool flag;
	if (isBuilding || (GetPropertyBool_0058E260(properties, 0x8a5e5db8, &flag) && flag))
		return true;
	return false;
}
#pragma code_seg()

#pragma code_seg(".text$0058E720")
void cSC4EffectsManager::DoOccupantInserted(cISC4Occupant *occupant)
{
	if (!effectMaps || cityClosing)
		return;
	if (!IsTrackedOccupant(occupant))
		return;
	cS3DBox3 bounds;
	occupant->GetBoundingBox(&bounds.min, &bounds.max);
	float height = bounds.max.y - bounds.min.y;
	SC4Rect<int32_t> cells;
	occupant->GetBoundingCityCells(cells);
	cells.right++;
	cells.bottom++;
	effectMaps->SetValueAboveTerrain(1, cells, height, 2);
	if (bounds.max.y > tallestBuildingAltitude)
		tallestBuildingAltitude = bounds.max.y;
}
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()

#pragma code_seg(".text$00590380")
void cSC4EffectsManager::DoOccupantRemoved(cISC4Occupant *occupant)
{
	typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > cOccupantList;
	if (!effectMaps || cityClosing)
		return;
	if (!IsTrackedOccupant(occupant))
		return;
	cS3DBox3 bounds;
	occupant->GetBoundingBox(&bounds.min, &bounds.max);
	SC4Rect<int32_t> cells;
	occupant->GetBoundingCityCells(cells);
	cells.right++; cells.bottom++;
	cells.left -= 2; cells.top -= 2; cells.right += 2; cells.bottom += 2;
	effectMaps->ResetValueToTerrain(1, cells);
	cells.left -= 2; cells.top -= 2; cells.right += 2; cells.bottom += 2;
	SC4Point<int32_t> southEast;
	SC4Point<int32_t> northWest;
	northWest.x = cells.left;
	northWest.y = cells.top;
	southEast.x = cells.right;
	southEast.y = cells.bottom;
	cOccupantList occupants;
	DAT_00b43d0c->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &northWest, &southEast, 0x278128a0, -1);
	for (cOccupantList::iterator it = occupants.begin(); it != occupants.end(); ++it)
	{
		DoOccupantInserted(*it);
		(*it)->Release();
	}
}
#pragma code_seg()
