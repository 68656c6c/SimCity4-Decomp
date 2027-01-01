#include <algorithm>
#include <list>
#include <numeric>
#include <vector>
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4City.h"

typedef std::vector<std::vector<uint8_t> > cUint8Grid_0079FEF0;

void GZDelete_0079FEF0(void *p);	// 0x5E5620

struct tRect_0079FEF0 { int left, top, right, bottom; };

// An iterator registers itself with its list, which can then tell it about removed lots.
struct cLotListIterator_0079FEF0;
struct cLotList_0079FEF0
{
	std::list<cISC4Lot *> lots;
	std::list<cLotListIterator_0079FEF0 *> iterators;	// 0x04
};
struct cLotListIterator_0079FEF0
{
	std::list<cISC4Lot *>::iterator current;
	cLotList_0079FEF0 *owner;	// 0x04
	bool HasMore() const { return owner && current != owner->lots.end(); }
	cISC4Lot *Next() { return *current++; }
};

extern cISC4City *DAT_00b43cec_0079FEF0;
extern cISC4LotManager *DAT_00b43d08_0079FEF0;

// Replaces the values of each lot's cells by their average (never 0) plus base.
#pragma code_seg(".text$0079FEF0")
void QuantizeGrid_0079FEF0(cUint8Grid_0079FEF0 *target, cUint8Grid_0079FEF0 *source, int base, uint32_t zoneMask)
{
	cISC4City *city = DAT_00b43cec_0079FEF0;
	city->CellCountX();
	city->CellCountZ();
	cLotListIterator_0079FEF0 *iterator = reinterpret_cast<cLotListIterator_0079FEF0 *>(DAT_00b43d08_0079FEF0->GetSafeLotIterator());
	while (iterator->HasMore())
	{
		cISC4Lot *lot = iterator->Next();
		if ((1 << lot->GetZoneType()) & zoneMask)
		{
			tRect_0079FEF0 cells;
			lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(cells));
			int area = (cells.bottom - cells.top + 1) * (cells.right - cells.left + 1);
			int sum = 0;
			for (int x = cells.left; x <= cells.right; ++x)
				sum = std::accumulate((*source)[x].begin() + cells.top, (*source)[x].begin() + cells.bottom + 1, sum);
			int average;
			if (sum < 0)
			{
				average = (sum - area / 2) / area;
				if (average == 0)
					average = -1;
			}
			else
			{
				average = (sum + area / 2) / area;
				if (average == 0)
					average = 1;
			}
			for (int x = cells.left; x <= cells.right; ++x)
				std::fill((*target)[x].begin() + cells.top, (*target)[x].begin() + cells.bottom + 1, (uint8_t)(base + average));
		}
	}
	if (iterator->owner)
		iterator->owner->iterators.remove(iterator);
	GZDelete_0079FEF0(iterator);
}
#pragma code_seg()
