#include "cSC4EffectsManager.h"

extern cISTETerrain *gTerrain_0058DE30;                           // 0x00B43CF8

#pragma code_seg(".text$0058DE30")
// The point on the terrain surface above a map position.
// The terrain pointer is read into a local between the fields of the result and the two call arguments;
// point.x is then read from memory again for the call, as in the original (0058DE3A, 0058DE3C).
cS3DVector3 cSC4EffectsManager::SurfacePointTo3D(const cS3DVector2 &point)
{
	cS3DVector3 result;
	result.x = point.x;
	result.z = point.y;
	cISTETerrain *terrain = gTerrain_0058DE30;
	float z = point.y;
	float x = point.x;
	result.y = terrain->GetAltitude(x, z);
	return result;
}
#pragma code_seg()
