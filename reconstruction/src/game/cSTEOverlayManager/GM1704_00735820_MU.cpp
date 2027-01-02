#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00735820")
cSTEOverlayManager::cOverlay &cSTEOverlayManager::cOverlay::operator=(const cOverlay &other)
{
	next = other.next;
	flags = other.flags;
	drawMode = other.drawMode;
	field_0x0a = other.field_0x0a;
	cells = other.cells;
	textureTransform = other.textureTransform;
	maskTransform = other.maskTransform;
	alpha = other.alpha;
	color = other.color;
	// The copy assignment of cRZAutoRefCount with its test written out: see cRZAutoRefCount.h.
	if (&other.texture != &texture)
		texture = other.texture.p;
	if (&other.stringTexture != &stringTexture)
		stringTexture = other.stringTexture.p;
	return *this;
}
#pragma code_seg()
