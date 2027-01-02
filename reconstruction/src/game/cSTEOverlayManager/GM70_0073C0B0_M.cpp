#include "cSTEOverlayManager.h"

#pragma code_seg(".text$0073C0B0")
uint32_t cSTEOverlayManager::AddDecal(const cISC4CachedStringTexture *texture, const cS3DVector2 &position, float size, float turns)
{
	return AddDecal(texture, 0, position, size, turns);
}
#pragma code_seg()
