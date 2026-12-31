// Names inferred from use.
#include <list>
#include "cISC4Lot.h"
#include "SC4CellRegion.h"
typedef std::list<cISC4Lot *> cLotList_004670C0;
class cISC4OccupantFilter_004670C0;
class cOccupantSet_004670C0;
class cSC4Demolition_004670C0
{
public:
	virtual void vfn_0x00_004670C0(); virtual void vfn_0x04_004670C0(); virtual void vfn_0x08_004670C0(); virtual void vfn_0x0c_004670C0();
	virtual void vfn_0x10_004670C0(); virtual void vfn_0x14_004670C0();
	virtual bool DemolishRegion_004670C0(bool apply, SC4CellRegion<int32_t> *region, int mode, uint32_t flags, bool forceCells,
		cISC4OccupantFilter_004670C0 *extraFilter, __int64 *cost, cOccupantSet_004670C0 *occupants, cISC4Lot *focus, int, int);
	virtual bool DemolishLots(bool apply, cLotList_004670C0 *lots, int mode, uint32_t flags, bool forceCells,
		cISC4OccupantFilter_004670C0 *extraFilter, __int64 *cost, cOccupantSet_004670C0 *occupants);
};
#pragma code_seg(".text$004670C0")
bool cSC4Demolition_004670C0::DemolishLots(bool apply, cLotList_004670C0 *lots, int mode, uint32_t flags, bool forceCells,
	cISC4OccupantFilter_004670C0 *extraFilter, __int64 *cost, cOccupantSet_004670C0 *occupants)
{
	cLotList_004670C0::iterator it = lots->begin();
	if (it == lots->end())
		return true;
	SC4Rect<int32_t> bounds;
	flags |= 0x2000;
	(*it)->GetBoundingRect(bounds);
	for (it = lots->begin(); it != lots->end(); ++it)
	{
		SC4Rect<int32_t> rect;
		(*it)->GetBoundingRect(rect);
		if (bounds.left >= rect.left) bounds.left = rect.left;
		if (bounds.top >= rect.top) bounds.top = rect.top;
		if (bounds.right <= rect.right) bounds.right = rect.right;
		if (bounds.bottom <= rect.bottom) bounds.bottom = rect.bottom;
	}
	SC4CellRegion<int32_t> region(bounds, false);
	for (it = lots->begin(); it != lots->end(); ++it)
	{
		cISC4Lot *lot = *it;
		if (lot->IsInDemolishableState())
		{
			SC4Rect<int32_t> rect;
			lot->GetBoundingRect(rect);
			for (int x = rect.left; x <= rect.right; ++x)
				for (int z = rect.top; z <= rect.bottom; ++z)
					region.SetCell(x, z, true);
		}
	}
	return DemolishRegion_004670C0(apply, &region, mode, flags, forceCells, extraFilter, cost, occupants, 0, 0, 0);
}
#pragma code_seg()
