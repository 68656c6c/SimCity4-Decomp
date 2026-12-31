#include <vector>
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4Demolition.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "gzcom.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4ZoneManager.h"
#include "cSC4NetworkRoutines.h"
// occupant filter base (0x005EA080 ctor): two vtables and one int
class cFilterBaseA_0061F7C0 { public: virtual void a0_0061F7C0(); };
class cFilterBaseB_0061F7C0 { public: cFilterBaseB_0061F7C0() {} virtual void b0_0061F7C0(); };
class cSC4OccupantFilter_0061F7C0 : public cFilterBaseA_0061F7C0, public cFilterBaseB_0061F7C0 { public: cSC4OccupantFilter_0061F7C0(); virtual void a0_0061F7C0(); virtual void b0_0061F7C0(); int x; };
class cDemolitionFilter_0061F7C0 : public cSC4OccupantFilter_0061F7C0   // vtables 0x00AA825C / 0x00AA8244
{
public:
    virtual void AddRef();
    virtual void Release();
    static void *operator new(unsigned int size) { return ::operator new(size); }
};
extern cISC4City *DAT_00b43cec_0061F7C0;   // 0x00B43CEC
extern cISC4OccupantManager *DAT_00b43d0c_0061F7C0;   // 0x00B43D0C
extern cISC4ZoneManager *DAT_00b43d14_0061F7C0; // 0x00B43D14
extern cISC4Demolition *DAT_00b43d00_0061F7C0;       // 0x00B43D00
// Collects the cells to demolish: every cell of the lots under the given cells that cannot be cleared by the demolisher is marked
// in a new region, which is then handed to the demolish tool. Returns true when there was nothing to do or the tool succeeded.
#pragma code_seg(".text$0061F7C0")
bool cSC4NetworkRoutines::ComputeDemolitionRegionForPlacementCells(const std::vector<SC4Point<int32_t> > &cells, SC4CellRegion<int32_t> *&region,
	int64_t &cost, std::set<cRZAutoRefCount<cISC4Occupant> > &occupants, cISC4OccupantFilter *filter)
{
	std::vector<SC4Rect<int32_t> > rects;
	SC4Rect<int32_t> bounds;
	bounds.left = 0x7fffffff;
	bounds.top = 0x7fffffff;
	bounds.right = 0;
	bounds.bottom = 0;
	std::vector<SC4Point<int32_t> >::const_iterator it = cells.begin();
	std::vector<SC4Point<int32_t> >::const_iterator end = cells.end();
	cISC4LotManager *lotManager = DAT_00b43cec_0061F7C0->GetLotManager();
	for (; it != end; ++it)
	{
		int x = it->x;
		int z = it->y;
		if (x < bounds.left)
			bounds.left = x;
		if (x >= bounds.right)
			bounds.right = x + 1;
		if (z < bounds.top)
			bounds.top = z;
		if (z >= bounds.bottom)
			bounds.bottom = z + 1;
		cISC4Lot *lot = lotManager->GetLot(x, z, false);
		if (lot)
		{
			SC4Rect<int32_t> lotRect;
			lot->GetBoundingRect(lotRect);
			lotRect.bottom++;
			lotRect.right++;
			if (bounds.left >= lotRect.left)
				bounds.left = lotRect.left;
			if (bounds.top >= lotRect.top)
				bounds.top = lotRect.top;
			if (bounds.right <= lotRect.right)
				bounds.right = lotRect.right;
			if (bounds.bottom <= lotRect.bottom)
				bounds.bottom = lotRect.bottom;
			rects.push_back(lotRect);
		}
	}
	if (bounds.right < bounds.left)
		return true;
	region = new SC4CellRegion<int32_t>(bounds, false);
	// both are kept in slots of their own over the loops ([esp+0x1c], [esp+0x18])
	cISC4OccupantManager *occupantManager = DAT_00b43d0c_0061F7C0;
	cISC4ZoneManager *zoneManager = DAT_00b43d14_0061F7C0;
	unsigned int types = 0;
	for (std::vector<SC4Rect<int32_t> >::iterator rect = rects.begin(); rect != rects.end(); ++rect)
	{
		for (int x = rect->left; x < rect->right; ++x)
		{
			for (int z = rect->top; z < rect->bottom; ++z)
			{
				int type = zoneManager->GetZoneType(x, z);
				if (type)
				{
					cISC4Occupant *occupant = 0;
					if (!occupantManager->GetFirstOccupantByStandardCityCell(occupant, x, z, filter))
					{
						region->SetCell(x, z, true);
						types |= 1 << type;
					}
					if (occupant)
						occupant->Release();
				}
			}
		}
	}
	if (types & 0xfc00)
		return false;
	cost = 0;
	cISC4Demolition *demolition = DAT_00b43d00_0061F7C0;
	cRZAutoRefCount<cDemolitionFilter_0061F7C0> demolitionFilter(new cDemolitionFilter_0061F7C0);
	return demolition->DemolishRegion(false, *region, 1, 0x2001, false, reinterpret_cast<cISC4OccupantFilter *>(demolitionFilter.p), &cost, &occupants, 0, 0, 0);
}
#pragma code_seg()
