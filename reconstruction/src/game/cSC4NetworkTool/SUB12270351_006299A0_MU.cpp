#include "cISC4Occupant.h"
#include "cSC4NetworkRoutines.h"
#include "cSC4NetworkTool.h"

void operator delete(void *memory);     // 0x5E5620
void operator delete[](void *memory);   // 0x5E5620

typedef std::set<cRZAutoRefCount<cISC4Occupant> > tOccupantSet_006299A0;
void UpdateHighlights_006299A0(tOccupantSet_006299A0 *previous, tOccupantSet_006299A0 *current);   // 0x61F5D0

inline cSC4NetworkCellInfo *GetCellInfo_006299A0(cSC4NetworkTool *tool, int x, int z) { return tool->GetCellInfo((z << 16) + x); }

#pragma code_seg(".text$006299A0")
// Collects the cells of the dragged network that still need demolition and works out what would be torn down there.
int32_t cSC4NetworkTool::UpdateOccupantHighlights(int32_t stepCount)
{
	if (validStepCount == 0)
	{
		ClearOccupantHighlights();
		return 0;
	}
	std::vector<SC4Point<int32_t> > demolitionCells;
	for (int32_t i = 0; i < validStepCount; i++)
	{
		if (steps[i].type != 3)
		{
			for (uint32_t j = steps[i].first; j <= steps[i].last; j++)
			{
				SC4Point<int32_t> cell(draggedCells[j].x, draggedCells[j].y);
				cSC4NetworkCellInfo *info = GetCellInfo_006299A0(this, cell.x, cell.y);
				if (!info || !info->isRaised)
					demolitionCells.push_back(cell);
			}
		}
	}
	for (std::vector<tAdditionalDraw>::iterator it = additionalDraws.begin(), last = additionalDraws.end(); it != last; ++it)
	{
		cSC4NetworkCellInfo *info = GetCellInfo_006299A0(this, it->x, it->z);
		if (!info || !info->isRaised)
			demolitionCells.push_back(SC4Point<int32_t>(it->x, it->z));
	}
	delete demolitionRegion;
	demolitionRegion = 0;
	tOccupantSet_006299A0 occupants;
	bool affordable = cSC4NetworkRoutines::ComputeDemolitionRegionForPlacementCells(demolitionCells, demolitionRegion, demolitionCost, occupants, networkFilter);
	UpdateHighlights_006299A0(&demolishedOccupants, &occupants);
	demolishedOccupants.swap(occupants);
	return affordable ? stepCount : stepCount - 1;
}
#pragma code_seg()
