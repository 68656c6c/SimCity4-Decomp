#include "cSTEOverlayManager.h"

#pragma code_seg(".text$007364F0")
void cSTEOverlayManager::SetOverlayFlags(uint32_t id, uint32_t flags)
{
	if (id == 0xffffffff)
		return;
	if (id & 0x80000000)
	{
		id = decals[id & 0x7fffffff].overlay;
		if (id & 0x80000000)
		{
			cRingDecal &ring = ringDecals[id & 0x7fffffff];
			for (int i = 0; i < 8; i++)
				SetOverlayFlags(ring.overlays[i], flags);
			return;
		}
	}
	if (flags & 1)
		overlays[id].flags |= kSelfLit;
}
#pragma code_seg()
