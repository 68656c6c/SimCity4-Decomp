#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00738160")
// The texture of a height map: u = (x + z) / scale, v = 1 - (altitude - offset) / scale. The elements are written in the order of the original.
void cSTEOverlayManager::SetHeightMapParams(uint32_t id, float scale, float offset)
{
	if (id == 0xffffffff)
		return;
	if (id & 0x80000000)
		id = decals[id & 0x7fffffff].overlay;
	float perMeter = 1.0f / scale;
	cS3DVector4 v(perMeter, -perMeter, perMeter, perMeter * offset + 1.0f);
	overlays[id].flags |= kHeightMap;
	cS3DMatrix4 &transform = overlays[id].textureTransform;
	transform[0][1] = 0.0f;
	transform[0][0] = v.x;
	transform[0][2] = 0.0f;
	transform[0][3] = 0.0f;
	transform[1][0] = 0.0f;
	transform[1][1] = v.y;
	transform[1][2] = 0.0f;
	transform[1][3] = 0.0f;
	transform[2][1] = 0.0f;
	transform[2][0] = v.z;
	transform[2][2] = 1.0f;
	transform[2][3] = 0.0f;
	transform[3][1] = v.w;
	transform[3][0] = 0.0f;
	transform[3][2] = 0.0f;
	transform[3][3] = 1.0f;
	if (!isDynamic)
		RedisplayStaticOverlay(id);
}
#pragma code_seg()
