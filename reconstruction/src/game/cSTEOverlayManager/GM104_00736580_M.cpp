#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00736580")
bool cSTEOverlayManager::OverlayIsEnabled(uint32_t id) const
{
	if (id == 0xffffffff)
		return false;
	if (id & 0x80000000)
	{
		id = decals[id & 0x7fffffff].overlay;
		if (id & 0x80000000)
			id = ringDecals[id & 0x7fffffff].overlays[0];
	}
	return overlays[id].flags & kEnabled;
}
#pragma code_seg()
