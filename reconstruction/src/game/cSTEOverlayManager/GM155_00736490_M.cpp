#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00736490")
void cSTEOverlayManager::DecalInfo(uint32_t id, cDecalInfo *info) const
{
	if (id != 0xffffffff && (id & 0x80000000))
		*info = decals[id & 0x7fffffff].info;
}
#pragma code_seg()
