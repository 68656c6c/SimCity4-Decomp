#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00738010")
void cSTEOverlayManager::SetOverlayColor(uint32_t id, const cS3DVector3 &color)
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
				SetOverlayColor(ring.overlays[i], color);
			return;
		}
	}
	overlays[id].color = color;
	if (!isDynamic)
		RedisplayStaticOverlay(id);
}
#pragma code_seg(".text$007380C0")
void cSTEOverlayManager::SetOverlayDrawMode(uint32_t id, tDrawMode mode)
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
				SetOverlayDrawMode(ring.overlays[i], mode);
			return;
		}
	}
	overlays[id].drawMode = (uint8_t)mode;
	if (!isDynamic)
		RedisplayStaticOverlay(id);
}
#pragma code_seg()
