#include "cSC43DRender.h"

#pragma code_seg(".text$007C38D0")
void cSC43DRender::RestoreBackingStore()
{
	if (shakeOffsetY == 0 && shakeOffsetX == 0)
	{
		RestoreBackingStore(0, 0, viewportWidth, viewportHeight, 0, 0);
		return;
	}
	int absX, sourceX, destX, absY, sourceY, destY;
	if (shakeOffsetX < 0)
	{
		absX = -shakeOffsetX;
		destX = 0;
		sourceX = -shakeOffsetX;
	}
	else
	{
		absX = shakeOffsetX;
		destX = shakeOffsetX;
		sourceX = 0;
	}
	if (shakeOffsetY < 0)
	{
		absY = -shakeOffsetY;
		destY = 0;
		sourceY = -shakeOffsetY;
	}
	else
	{
		absY = shakeOffsetY;
		destY = shakeOffsetY;
		sourceY = 0;
	}
	RestoreBackingStore(sourceX, sourceY, viewportWidth - absX, viewportHeight - absY, destX, destY);
}
#pragma code_seg()
