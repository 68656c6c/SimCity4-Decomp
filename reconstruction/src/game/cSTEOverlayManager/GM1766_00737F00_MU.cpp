#include "cSTEOverlayManager.h"

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

#pragma code_seg(".text$00737F00")
// A static overlay takes the new alpha, and its cells are displayed again, only if alpha becomes 0 or 1 or changes by more than 0.05.
void cSTEOverlayManager::SetOverlayAlpha(uint32_t id, float alpha)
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
				SetOverlayAlpha(ring.overlays[i], alpha);
			return;
		}
	}
	if (!isDynamic)
	{
		float &overlayAlpha = overlays[id].alpha;
		float old = overlayAlpha;
		if (old != alpha && (alpha == 0.0f || alpha == 1.0f || fabs(alpha - old) > 0.05))
		{
			overlayAlpha = alpha;
			RedisplayStaticOverlay(id);
		}
	}
	else
	{
		overlays[id].alpha = alpha;
	}
}
#pragma code_seg()
