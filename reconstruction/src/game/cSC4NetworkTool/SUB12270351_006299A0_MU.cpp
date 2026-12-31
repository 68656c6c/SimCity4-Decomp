#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cISC4Occupant.h"
#include "cSC4NetworkRoutines.h"

void operator delete(void *memory);     // 0x5E5620
void operator delete[](void *memory);   // 0x5E5620

// a run of cells of the dragged network: indices of the first and last cell
struct tCellRun_006299A0
{
	uint32_t first, last;
	int32_t type;
};
struct tPathTile_006299A0
{
	SC4Point<int32_t> cell;
	char pad_0x08[12];
};
struct tCellInfo_006299A0
{
	char pad_0x00[0x56];
	bool isFixed;   // 0x56: such a cell needs no demolition
};

typedef std::set<cRZAutoRefCount<cISC4Occupant> > tOccupantSet_006299A0;
void UpdateHighlights_006299A0(tOccupantSet_006299A0 *previous, tOccupantSet_006299A0 *current);   // 0x61F5D0

class cSC4NetworkTool_006299A0
{
public:
	virtual void vfn_0x00_006299A0(); virtual void vfn_0x04_006299A0(); virtual void vfn_0x08_006299A0(); virtual void vfn_0x0c_006299A0();
	virtual void vfn_0x10_006299A0(); virtual void vfn_0x14_006299A0(); virtual void vfn_0x18_006299A0(); virtual void vfn_0x1c_006299A0();
	virtual void vfn_0x20_006299A0(); virtual void vfn_0x24_006299A0(); virtual void vfn_0x28_006299A0(); virtual void vfn_0x2c_006299A0();
	virtual void vfn_0x30_006299A0(); virtual void vfn_0x34_006299A0(); virtual void vfn_0x38_006299A0(); virtual void vfn_0x3c_006299A0();
	virtual void vfn_0x40_006299A0();
	virtual void ClearOccupantHighlights_006299A0();     // 0x44

	int32_t UpdateOccupantHighlights(int32_t count);

private:
	tCellInfo_006299A0 *GetCellInfo_006299A0(int32_t x, int32_t z) { return GetCellInfo_006299A0((z << 16) + x); }
	tCellInfo_006299A0 *GetCellInfo_006299A0(uint32_t key);   // 0x633220

	char pad_0x08[0x54 - 0x08];
	std::vector<tCellRun_006299A0> runs;             // 0x54
	std::vector<SC4Point<int32_t> > cells;               // 0x60
	char pad_0x6c[0xc];
	int32_t runCount;                       // 0x78
	char pad_0x7c[0x74];
	std::vector<tPathTile_006299A0> path;            // 0xf0
	char pad_0xfc[0x114];
	SC4CellRegion<int32_t> *demolitionRegion;    // 0x210
	tOccupantSet_006299A0 demolishedOccupants;       // 0x214
	int64_t demolitionCost;                 // 0x220
	char pad_0x228[0x364 - 0x228];
	cISC4OccupantFilter *networkFilter;     // 0x364
};

#pragma code_seg(".text$006299A0")
// Collects the cells of the dragged network that still need demolition and works out what would be torn down there.
int32_t cSC4NetworkTool_006299A0::UpdateOccupantHighlights(int32_t count)
{
	if (runCount == 0)
	{
		ClearOccupantHighlights_006299A0();
		return 0;
	}
	std::vector<SC4Point<int32_t> > demolitionCells;
	for (int32_t i = 0; i < runCount; i++)
	{
		if (runs[i].type != 3)
		{
			for (uint32_t j = runs[i].first; j <= runs[i].last; j++)
			{
				SC4Point<int32_t> cell(cells[j].x, cells[j].y);
				tCellInfo_006299A0 *info = GetCellInfo_006299A0(cell.x, cell.y);
				if (!info || !info->isFixed)
					demolitionCells.push_back(cell);
			}
		}
	}
	for (std::vector<tPathTile_006299A0>::iterator it = path.begin(), last = path.end(); it != last; ++it)
	{
		tCellInfo_006299A0 *info = GetCellInfo_006299A0(it->cell.x, it->cell.y);
		if (!info || !info->isFixed)
			demolitionCells.push_back(SC4Point<int32_t>(it->cell.x, it->cell.y));
	}
	delete demolitionRegion;
	demolitionRegion = 0;
	tOccupantSet_006299A0 occupants;
	bool affordable = cSC4NetworkRoutines::ComputeDemolitionRegionForPlacementCells(demolitionCells, demolitionRegion, demolitionCost, occupants, networkFilter);
	UpdateHighlights_006299A0(&demolishedOccupants, &occupants);
	demolishedOccupants.swap(occupants);
	return affordable ? count : count - 1;
}
#pragma code_seg()
