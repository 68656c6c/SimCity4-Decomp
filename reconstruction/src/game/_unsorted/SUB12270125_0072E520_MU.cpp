#include <list>
#include <vector>
#include "cRZRect.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4LotDeveloper.h"
#include "cISC4TrafficSimulator.h"
#include "cSC4Lot.h"
class cLotIterator_0072E520 { public: void InsertLot(cISC4Lot *const *lot); }; // 0x72C810
extern cISC4TrafficSimulator *DAT_00b43da8_0072E520;
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68_0072E520;

// walks the cells of a rectangle; same layout as the iterators of the integrated 0x700510 and 0x72E2B0
struct cCellIterator_0072E520
{
	char state; // 0 before the first cell, 1 running, 2 finished
	int x, z;
	int step;
	cRZRect bounds;
	// codegen-only: __forceinline because the plain constructor stays a call (0.537), the original expands it here
	__forceinline cCellIterator_0072E520(const cRZRect &area, int startX, int startZ) : step(1), bounds(area)
	{
		if (bounds.right < bounds.left)
			bounds.right = bounds.left;
		if (bounds.bottom < bounds.top)
			bounds.bottom = bounds.top;
		x = startX;
		z = startZ;
		state = 0;
		if (!bounds.ContainsInclusive(x, z))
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
// list of lots with its own element count
struct cLotList_0072E520
{
	std::list<cISC4Lot *> lots;
	int field_0x04;
	int count;
	void push_back(cISC4Lot *const &lot) { lots.push_back(lot); ++count; }
};
class cSC4LotManager_0072E520
{
public:
	bool CreateLot(int cellX, int cellZ, int width, int depth, uint32_t facing, cISC4Lot **lot);

	char pad_0x00[0x50];
	std::vector<std::vector<cISC4Lot *> > lotGrid; // +0x50
	cLotList_0072E520 lotList;                              // +0x5c
};

#pragma code_seg(".text$0072E520")
bool cSC4LotManager_0072E520::CreateLot(int cellX, int cellZ, int width, int depth, uint32_t facing, cISC4Lot **lot)
{
	*lot = new cSC4Lot(cellX, cellZ, width, depth, facing);
	(*lot)->AddRef();
	(*lot)->Init();
	(*lot)->SetState(1, 0, 0);
	cCellIterator_0072E520 cell(cRZRect(cellX, cellZ, cellX + width - 1, cellZ + depth - 1), cellX, cellZ);
	(*lot)->AddRef();
	while (cell.GetNext())
		lotGrid[cell.x][cell.z] = *lot;
	cLotIterator_0072E520 *iterator = reinterpret_cast<cLotIterator_0072E520 *>(DAT_00b43da8_0072E520->GetDesiredLotInsertionPoint());
	if (iterator)
		iterator->InsertLot(lot);
	else
		lotList.push_back(*lot);
	DAT_00b43d68_0072E520->GetLotDeveloper()->SetEmptyLotBaseTexture(*lot);
	return *lot != 0;
}
#pragma code_seg()
