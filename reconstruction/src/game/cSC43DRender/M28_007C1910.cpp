#include "cIGZString.h"
#include "cSC43DRender.h"

extern unsigned char DAT_00b0dc19;

#pragma code_seg(".text$007C1910")
cISC4LightingManager *cSC43DRender::GetLightingManager()
{
	return lightingManager;
}

#pragma code_seg(".text$007C1920")
void cSC43DRender::GetViewportSize(uint32_t &width, uint32_t &height)
{
	width = viewportWidth;
	height = viewportHeight;
}

#pragma code_seg(".text$007C1940")
void cSC43DRender::SetViewportSize(uint32_t width, uint32_t height)
{
	viewportWidth = width;
	viewportHeight = height;
	drawCorners[2] = width;
	drawCorners[3] = height;
}

#pragma code_seg(".text$007C1960")
void cSC43DRender::SetSubpixelImageBias(float biasX, float biasY)
{
	subpixelImageBiasX = biasX;
	subpixelImageBiasY = biasY;
}

#pragma code_seg(".text$007C2330")
void cSC43DRender::GetShakeOffsets(float &offsetX, float &offsetY)
{
	offsetX = (float)shakeOffsetX;
	offsetY = (float)shakeOffsetY;
}

#pragma code_seg(".text$007C2350")
void cSC43DRender::SetViewportClearColor(const float *color)
{
	flag_0x1A0 = false;
	clearColor.red = color[0];
	clearColor.green = color[1];
	clearColor.blue = color[2];
	clearColor.alpha = color[3];
}

#pragma code_seg(".text$007C25F0")
cIGZBuffer *cSC43DRender::GetBackgroundPicture(bool *inWorld)
{
	if (inWorld)
		*inWorld = backgroundInWorld;
	return backgroundPicture;
}

#pragma code_seg(".text$007C2750")
bool cSC43DRender::GetBackingStoreEnabled()
{
	return *(bool *)&DAT_00b0dc19;
}

#pragma code_seg(".text$007C2C00")
bool cSC43DRender::GetViewFogEnabled()
{
	return viewFogEnabled;
}

#pragma code_seg(".text$007C2C30")
bool cSC43DRender::GetLightingEnabled()
{
	return lightingEnabled;
}

#pragma code_seg(".text$007C2DB0")
void cSC43DRender::GetStatsString2(cIGZString &text)
{
	text.Sprintf("QGT:%u MST:%u MTC:%u, MC1:%u MDC:%u AIT:%u AMT:%u ART:%u TPT%u MPT:%u",
		field_0x2A4, field_0x2A8, field_0x2B0, field_0x2B4, field_0x2B8, field_0x2C0, field_0x2C4, field_0x2C8, field_0x2CC, field_0x2D0);
}
#pragma code_seg()
