#include "cSC4ModelMaker.h"

#pragma code_seg(".text$0048EAE0")
void cSC4ModelMaker::UpdateFocusOfBackgroundLoad()
{
	if (usesBackgroundLoader)
	{
		int32_t distanceZ = abs(viewCenter.y - lastLoadCenter.y);
		int32_t distanceX = abs(viewCenter.x - lastLoadCenter.x);
		if ((uint32_t)(distanceZ + distanceX) > 4)
		{
			backgroundLoader->RefocusLoadToNewViewLocation(modelLoadRect, viewCenter);
			lastLoadCenter = viewCenter;
		}
	}
}
#pragma code_seg()
