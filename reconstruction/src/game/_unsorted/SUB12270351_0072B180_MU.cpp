#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4ZoneDeveloper.h"
#include "SC4CellRegion.h"

class cRegionView_0x40_0072B180   // the class name is not known
{
public:
	virtual void vfn_0x00_0072B180();
	virtual void vfn_0x04_0072B180();
	virtual void vfn_0x08_0072B180();
	virtual void vfn_0x0c_0072B180();
	virtual void vfn_0x10_0072B180();
	virtual void vfn_0x14_0072B180();
	virtual void vfn_0x18_0072B180();
	virtual void vfn_0x1c_0072B180();
	virtual void vfn_0x20_0072B180();
	virtual void vfn_0x24_0072B180();
	virtual void vfn_0x28_0072B180();
	virtual void ShowRegion(const SC4CellRegion<int32_t> *region, int, int, int, int, int, int, int, int, int);   // +0x2c
};
class cLotDeveloper_0x50_0072B180   // the class name is not known
{
public:
	virtual void vfn_0x00_0072B180();
	virtual void vfn_0x04_0072B180();
	virtual void vfn_0x08_0072B180();
	virtual void vfn_0x0c_0072B180();
	virtual void vfn_0x10_0072B180();
	virtual void vfn_0x14_0072B180();
	virtual void vfn_0x18_0072B180();
	virtual void vfn_0x1c_0072B180();
	virtual void vfn_0x20_0072B180();
	virtual void vfn_0x24_0072B180();
	virtual void vfn_0x28_0072B180();
	virtual void vfn_0x2c_0072B180();
	virtual void vfn_0x30_0072B180();
	virtual void vfn_0x34_0072B180();
	virtual void vfn_0x38_0072B180();
	virtual void vfn_0x3c_0072B180();
	virtual void vfn_0x40_0072B180();
	virtual void vfn_0x44_0072B180();
	virtual void vfn_0x48_0072B180();
	virtual void vfn_0x4c_0072B180();
	virtual void vfn_0x50_0072B180();
	virtual void vfn_0x54_0072B180();
	virtual void vfn_0x58_0072B180();
	virtual void vfn_0x5c_0072B180();
	virtual void vfn_0x60_0072B180();
	virtual void vfn_0x64_0072B180();
	virtual void vfn_0x68_0072B180();
	virtual void vfn_0x6c_0072B180();
	virtual void vfn_0x70_0072B180();
	virtual void vfn_0x74_0072B180();
	virtual void vfn_0x78_0072B180();
	virtual void vfn_0x7c_0072B180();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88_0072B180();
	virtual void vfn_0x8c_0072B180();
	virtual void vfn_0x90_0072B180();
	virtual void vfn_0x94_0072B180();
	virtual void vfn_0x98_0072B180();
	virtual void vfn_0x9c_0072B180();
	virtual void vfn_0xa0_0072B180();
	virtual void vfn_0xa4_0072B180();
	virtual void vfn_0xa8_0072B180();
	virtual void LotChanged(cISC4Lot *lot);   // +0xac
	virtual void vfn_0xb0_0072B180();
	virtual void vfn_0xb4_0072B180();
	virtual bool vfn_0xb8();
};
class cSC4ZoneDeveloper_0072B180 : public cISC4ZoneDeveloper, public cISC4LotManager
{
public:
	void UpdateRegion(const SC4CellRegion<int32_t> &region);

	char pad_0x08[0x40 - 0x08];
	cRegionView_0x40_0072B180 *field_0x40;
	char pad_0x44[0x50 - 0x44];
	cLotDeveloper_0x50_0072B180 *field_0x50;
};
// walks the cells of a rectangle, as in 0x72E520
struct cCellIterator_0072B180
{
	char state; // 0 before the first cell, 1 running, 2 finished
	int x, z;
	int step;
	SC4Rect<int32_t> bounds;
	cCellIterator_0072B180() : step(1) {}
	void SetBounds(int left, int top, int right, int bottom)
	{
		bounds = SC4Rect<int32_t>(left, top, right, bottom);
		if (bounds.right < bounds.left)
			bounds.right = bounds.left;
		if (bounds.bottom < bounds.top)
			bounds.bottom = bounds.top;
	}
	void SetPosition(int newX, int newZ)
	{
		x = newX;
		z = newZ;
		state = 0;
		if (!bounds.Contains(x, z))
			state = 2;
	}
	bool GetNext()
	{
		if (state == 2)
			return false;
		if (state == 0)
		{
			state = 1;
			return true;
		}
		if (++x > bounds.right)
		{
			x = bounds.left;
			if (++z > bounds.bottom)
			{
				state = 2;
				return false;
			}
		}
		return true;
	}
};
#pragma code_seg(".text$0072B180")
// Updates the lots in a region and shows the cells that have none.
void cSC4ZoneDeveloper_0072B180::UpdateRegion(const SC4CellRegion<int32_t> &region)
{
	cCellIterator_0072B180 cell;
	cell.SetBounds(region.mBounds.left, region.mBounds.top, region.mBounds.right, region.mBounds.bottom);
	cell.SetPosition(region.mBounds.left, region.mBounds.top);
	bool changed = false;
	SC4CellRegion<int32_t> emptyCells_0072B180(region.mBounds, false);
	bool updateAll = field_0x50->vfn_0xb8();
	while (cell.GetNext())
	{
		if (!region.Contains(cell.x, cell.z))
			continue;
		cISC4Lot *lot = GetLot(cell.x, cell.z, true);
		if (lot)
		{
			int oldZoneType = lot->GetZoneType();
			lot->UpdateZoneType();
			if (lot->GetZoneType() != oldZoneType && (updateAll || lot->GetState() < 2))
				field_0x50->LotChanged(lot);
		}
		else if (!GetLot(cell.x, cell.z, false))
		{
			emptyCells_0072B180.SetCell(cell.x, cell.z, true);
			changed = true;
		}
	}
	if (changed)
		field_0x40->ShowRegion(&emptyCells_0072B180, 0, 1, 1, 0, 1, 0, 0, 0, 0);
}
#pragma code_seg()
