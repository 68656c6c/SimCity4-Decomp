#include "cSC4EffectsManager.h"
#include <algorithm>
#include "SC4RenderPropertyDescriptions.h"
#include "SC4ViewUtilities.h"

extern cSC4RenderProperties *DAT_00b43cc4_00593BE0;
extern SC4ViewUtilities *DAT_00b43dd8_00593BE0;

enum { kParticleSizeThreshold = 11 };   // id of a render property

#pragma code_seg(".text$00593BE0")
void cSC4EffectsManager::DoZoomChanged(int newZoom)
{
	zoom = newZoom;
	int newLOD = newZoom - lodBias + 1;
	previousLOD = lod;
	lod = std::max(1, newLOD);
	float position = (float)newZoom * 0.25f;
	globalParams.cameraScale = globalParams.camera.ScaleAt(position);
	globalParams.particleSizeThreshold = DAT_00b43cc4_00593BE0->floatProperties[kParticleSizeThreshold].value.real * DAT_00b43dd8_00593BE0->pixelSize;
	UpdateActiveVisualEffects();
}
#pragma code_seg()
