#include "cISC4Lot.h"
#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$00704630")
// The place of the candidate. Without a facing it is the one of its lot.
void cSC4TractDeveloper::GetBoundingRect(CandidateLot *candidate)
{
	SC4Rect<int32_t> &bounds = candidate->bounds;
	if (bounds.left < 0 || bounds.top < 0 || bounds.right < 0 || bounds.bottom < 0)
	{
		if (candidate->facing == -1)
		{
			candidate->facing = candidate->lot->GetFacing();
			candidate->lot->GetSize(candidate->width, candidate->depth);
			candidate->lot->GetLocation(candidate->cellX, candidate->cellZ);
			candidate->lot->GetBoundingRect(bounds);
			return;
		}
		switch (candidate->facing)
		{
		case 0:
			bounds.left = candidate->cellX - candidate->width + 1;
			bounds.right = candidate->cellX;
			bounds.top = candidate->cellZ;
			bounds.bottom = candidate->depth + candidate->cellZ - 1;
			return;
		case 1:
			bounds.left = candidate->cellX - candidate->depth + 1;
			bounds.right = candidate->cellX;
			bounds.top = candidate->cellZ - candidate->width + 1;
			bounds.bottom = candidate->cellZ;
			return;
		case 2:
			bounds.left = candidate->cellX;
			bounds.right = candidate->width + candidate->cellX - 1;
			bounds.top = candidate->cellZ - candidate->depth + 1;
			bounds.bottom = candidate->cellZ;
			return;
		case 3:
			bounds.left = candidate->cellX;
			bounds.right = candidate->depth + candidate->cellX - 1;
			bounds.top = candidate->cellZ;
			bounds.bottom = candidate->width + candidate->cellZ - 1;
			break;
		}
	}
}
#pragma code_seg()
