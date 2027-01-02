#include "cISC43DRender.h"
#include "cSC4ModelMaker.h"
#include "SC4ViewUtilities.h"

struct cTerrainRect { float minX, minZ, maxX, maxZ; };   // four members of SC4ViewUtilities; the original copies them as one

extern SC4ViewUtilities *DAT_00b43dd8;
extern cISC43DRender *g3DRender;
extern float DAT_00b216f8_0048F660;   // 0xB216F8, not in the image: set at start-up

// codegen-only: __forceinline; with plain inline cl calls both helpers out of line (415 B, rel 0.51)
__forceinline int32_t FloorToInt(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	int32_t result = reinterpret_cast<int32_t &>(biased) - 0x4b400000;
	if (value == static_cast<float>(result + 1))
		result = result + 1;
	return result;
}
__forceinline int32_t CeilToInt(float value)
{
	float biased = (value + 0.5f) + 12582912.0f;
	int32_t result = reinterpret_cast<int32_t &>(biased) - 0x4b400000;
	if (value == static_cast<float>(result - 1))
		result = result - 1;
	return result;
}

#pragma code_seg(".text$0048F660")
void cSC4ModelMaker::UpdateModelLoadRect()
{
	SC4ViewUtilities *view = DAT_00b43dd8;
	cISC43DRender *render = g3DRender;
	if (view && render)
	{
		int32_t viewZoom = view->zoom;
		cTerrainRect rect = *reinterpret_cast<cTerrainRect *>(&view->terrainMinX);
		modelLoadRect.left = FloorToInt(rect.minX * 0.0625f);
		modelLoadRect.right = CeilToInt(rect.maxX * 0.0625f);
		modelLoadRect.top = FloorToInt(rect.minZ * 0.0625f);
		modelLoadRect.bottom = CeilToInt(rect.maxZ * 0.0625f);
		cS3DVector3 center = view->terrainCentre;
		center += cS3DVector3(DAT_00b216f8_0048F660 * 2.0f, 0.0f, DAT_00b216f8_0048F660 * 2.0f);
		render->GetCameraControl();
		viewCenter.x = FloorToInt(center.x * 0.0625f);
		viewCenter.y = FloorToInt(center.z * 0.0625f);
		if (usesBackgroundLoader && backgroundLoader)
			backgroundLoader->ExpandLoadRect(modelLoadRect, viewZoom);
		else
			modelLoadRect.Inflate(loadRadius[viewZoom]);
		if (modelLoadRect.left < 0)
			modelLoadRect.left = 0;
		if (modelLoadRect.top < 0)
			modelLoadRect.top = 0;
		if (modelLoadRect.right >= cityWidth)
			modelLoadRect.right = cityWidth - 1;
		if (modelLoadRect.bottom >= cityDepth)
			modelLoadRect.bottom = cityDepth - 1;
	}
}
#pragma code_seg()
