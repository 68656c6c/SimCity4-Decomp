#include "cSTEOverlayManager.h"

bool operator!=(const cS3DVector2 &a, const cS3DVector2 &b);   // 0x007352D0, more than 0.0001 apart in x or y

#pragma code_seg(".text$0073AD80")
void cSTEOverlayManager::MoveDecal(uint32_t id, const cS3DVector2 &position)
{
	if (id != 0xffffffff && (id & 0x80000000))
	{
		cDecal &decal = decals[id & 0x7fffffff];
		if (position != decal.info.position)
		{
			decal.info.position = position;
			UpdateDecal(decal, !isDynamic);
		}
	}
}
#pragma code_seg()
