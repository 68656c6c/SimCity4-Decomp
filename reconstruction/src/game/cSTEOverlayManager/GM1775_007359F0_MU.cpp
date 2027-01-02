#include "cSTEOverlayManager.h"

#pragma code_seg(".text$007359F0")
cSTEOverlayManager::cOverlay::cOverlay(const cOverlay &other)
	: next(other.next), flags(other.flags), drawMode(other.drawMode), field_0x0a(other.field_0x0a), cells(other.cells),
	textureTransform(other.textureTransform), maskTransform(other.maskTransform), alpha(other.alpha), color(other.color),
	texture(other.texture), stringTexture(other.stringTexture)
{
}
#pragma code_seg()
