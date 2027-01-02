#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00736640")
cS3DVector3 cSTEOverlayManager::OverlayColor(uint32_t id) const
{
	if (id == 0xffffffff)
		return cS3DVector3(0.0f, 0.0f, 0.0f);
	if (id & 0x80000000)
	{
		id = decals[id & 0x7fffffff].overlay;
		if (id & 0x80000000)
			id = ringDecals[id & 0x7fffffff].overlays[0];
	}
	return overlays[id].color;
}
#pragma code_seg()
