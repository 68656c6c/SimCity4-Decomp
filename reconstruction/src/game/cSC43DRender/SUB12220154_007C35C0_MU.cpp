#include "cS3DVector3.h"
#include "cISC4ViewObject3D.h"
#include "cISTETerrainView.h"
#include "SC4ViewUtilities.h"
#include "cSC43DRender.h"

#pragma code_seg(".text$007C35C0")
bool cSC43DRender::PickTerrain(const float *rayOrigin, const float *rayDirection, float *result, bool useGroundPlane, bool option)
{
	const cS3DVector3 &origin = *reinterpret_cast<const cS3DVector3 *>(rayOrigin);
	const cS3DVector3 &direction = *reinterpret_cast<const cS3DVector3 *>(rayDirection);
	bool hit = false;
	if (terrainView)
	{
		cISTETerrainView *picker = 0;
		if (terrainView->QueryInterface(0x6771477d, (void **)&picker))
			// the original copies both vectors before each call
			hit = picker->Pick(cS3DVector3(origin), cS3DVector3(direction), drawContext, result, option);
		else
			hit = terrainView->Pick(cS3DVector3(origin), cS3DVector3(direction), drawContext, result);
		if (!hit)
		{
			cS3DVector3 raised(origin.x, origin.y + 4.0f, origin.z);
			if (picker)
				hit = picker->Pick(cS3DVector3(raised), cS3DVector3(direction), drawContext, result, option);
			else
				hit = terrainView->Pick(cS3DVector3(raised), cS3DVector3(direction), drawContext, result);
			if (!hit && useGroundPlane)
				hit = viewUtilities->RayIntersectsGroundPlane(rayOrigin, rayDirection, result);
		}
		if (picker)
			picker->Release();
	}
	return hit;
}
#pragma code_seg()
