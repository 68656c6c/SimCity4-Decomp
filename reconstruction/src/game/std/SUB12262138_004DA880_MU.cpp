// cSC4ViewInputControlZone_004DA880, flood fill: the cells of one kind that touch the start cell.
// Zone type 0 is the dezone tool: it takes zoned cells, every other tool takes unzoned ones.
#include <list>
#include <algorithm>
#include <stdlib.h>
#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISC4ZoneManager.h"
#include "SC4CellRegion.h"

struct tCell_004DA880
{
	int x, z;
	tCell_004DA880(int cellX, int cellZ) : x(cellX), z(cellZ) {}
	bool operator==(const tCell_004DA880 &other) const { return x == other.x && z == other.z; }
};
typedef std::list<tCell_004DA880> tCellList_004DA880;

extern cISC4City *gCity_004DA880;                        // 0xB43CEC

struct cSC4ViewInputControlZone_004DA880
{
	char pad_0x00[0x30];
	cISC4ZoneManager *mZoneManager;                   // +0x30
	cISC4LotManager *mLotManager;                     // +0x34
	char pad_0x38[4];
	int mZoneType;                                    // +0x3c
	bool CanFillCell(const tCell_004DA880 &cell, const tCell_004DA880 &start, int maximumDistance, const tCellList_004DA880 &cells);
	SC4CellRegion<int32_t> *FloodFillRegion(tCell_004DA880 start);
};

// A cell can be filled when its zone suits the tool, it is not in the list yet and it is less than
// maximumDistance cells from the start on both axes.
#pragma code_seg(".text$004DA880")
bool cSC4ViewInputControlZone_004DA880::CanFillCell(const tCell_004DA880 &cell, const tCell_004DA880 &start, int maximumDistance, const tCellList_004DA880 &cells)
{
	bool result = false;
	int type = mZoneManager->GetZoneType(cell.x, cell.z);
	if (mZoneType == 0)
	{
		if (type != 0 && type != 0xf && type != 0xb && type != 0xc)
		{
			if (std::find(cells.begin(), cells.end(), cell) == cells.end()
				&& abs(start.x - cell.x) < maximumDistance && abs(start.z - cell.z) < maximumDistance)
				result = true;
		}
	}
	else if (type == 0)
	{
		if (std::find(cells.begin(), cells.end(), cell) == cells.end()
			&& abs(start.x - cell.x) < maximumDistance && abs(start.z - cell.z) < maximumDistance
			&& mLotManager->CanCreateLot(cell.x, cell.z, 1, 1, 1, 0, 0) == 8)
			result = true;
	}
	return result;
}
#pragma code_seg()

// Region of the cells connected with the start cell, or 0 when the start cell itself cannot be filled.
// The caller owns the region.
#pragma code_seg(".text$004DAA20")
SC4CellRegion<int32_t> *cSC4ViewInputControlZone_004DA880::FloodFillRegion(tCell_004DA880 start)
{
	cISC4City *city = gCity_004DA880;
	int lastX = city->CellCountX() - 1;
	int lastZ = city->CellCountZ() - 1;
	tCellList_004DA880 cells;
	if (CanFillCell(start, start, 8, cells))
		cells.push_back(start);

	SC4Rect<int32_t> bounds(start.x, start.z, start.x, start.z);
	for (tCellList_004DA880::iterator it = cells.begin(); it != cells.end(); ++it)
	{
		if ((*it).x < bounds.left)
			bounds.left = (*it).x;
		if ((*it).x > bounds.right)
			bounds.right = (*it).x;
		if ((*it).z < bounds.top)
			bounds.top = (*it).z;
		if ((*it).z > bounds.bottom)
			bounds.bottom = (*it).z;
		if ((*it).z > 0)
		{
			tCell_004DA880 next((*it).x, (*it).z - 1);
			if (CanFillCell(next, start, 8, cells))
				cells.push_back(next);
		}
		if ((*it).z < lastZ)
		{
			tCell_004DA880 next((*it).x, (*it).z + 1);
			if (CanFillCell(next, start, 8, cells))
				cells.push_back(next);
		}
		if ((*it).x > 0)
		{
			tCell_004DA880 next((*it).x - 1, (*it).z);
			if (CanFillCell(next, start, 8, cells))
				cells.push_back(next);
		}
		if ((*it).x < lastX)
		{
			tCell_004DA880 next((*it).x + 1, (*it).z);
			if (CanFillCell(next, start, 8, cells))
				cells.push_back(next);
		}
	}
	if (!cells.empty())
	{
		SC4CellRegion<int32_t> *region = new SC4CellRegion<int32_t>(bounds, false);
		for (tCellList_004DA880::iterator it = cells.begin(); it != cells.end(); ++it)
			region->SetCell((*it).x, (*it).z, true);
		return region;
	}
	return 0;
}
#pragma code_seg()
