#include "cSC4Lot.h"
#include "cISTETerrainView.h"

cISTETerrainView *FUN_00602160_006BF220();   // 0x00602160, the terrain view or 0

#pragma code_seg(".text$006BF220")
void cSC4Lot::SetFlags(uint32_t dwFlags)
{
	uint8_t oldFlags = mFlags;
	int8_t newFlags = dwFlags;
	mFlags = newFlags;
	if (((oldFlags ^ newFlags) & kFlagLevelled) != 0)
	{
		cISTETerrainView *terrainView = FUN_00602160_006BF220();
		if (terrainView)
		{
			if (mFlags & kFlagLevelled)
			{
				for (int32_t x = mCells.left; x <= mCells.right; x++)
				{
					for (int32_t z = mCells.top; z <= mCells.bottom; z++)
						terrainView->LevelCell(x, z, mAltitude);
				}
			}
			else
			{
				for (int32_t x = mCells.left; x <= mCells.right; x++)
				{
					for (int32_t z = mCells.top; z <= mCells.bottom; z++)
						terrainView->RemoveCellLevelling(x, z);
				}
			}
		}
	}
}
#pragma code_seg()
