#include "cSTEOverlayManager.h"

extern const cS3DVector3 DAT_00b0d4e4;   // white

#pragma code_seg(".text$00735F40")
cSTEOverlayManager::cOverlay::cOverlay() : flags(0), drawMode(0), field_0x0a(0), textureTransform(true), alpha(1.0f), color(DAT_00b0d4e4)
{
	flags |= kEnabled;
}
#pragma code_seg()
