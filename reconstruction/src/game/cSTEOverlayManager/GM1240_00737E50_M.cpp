#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00737E50")
void cSTEOverlayManager::SetOverlayEnabled(uint32_t id, bool enabled)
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
				SetOverlayEnabled(ring.overlays[i], enabled);
			return;
		}
	}
	uint32_t &flags = overlays[id].flags;
	if (enabled)
		flags |= kEnabled;
	else
		flags &= ~kEnabled;
	if (!isDynamic)
		RedisplayStaticOverlay(id);
}
#pragma code_seg()
