#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061D660")
void cSC4NetworkOccupantWithPreBuiltModel::TransformNode(cS3DVector3 &vector)
{
	uint8_t rotation = GetRotation();
	uint8_t flip = GetFlip();
	float x, z;
	switch (rotation)
	{
	case 0: x = vector.x; z = vector.z; break;
	case 1: x = -vector.z; z = vector.x; break;
	case 2: x = -vector.x; z = -vector.z; break;
	case 3: x = vector.z; z = -vector.x; break;
	}
	if (flip) x = -x;
	if (pathIDOverride) { x += pathOffsetX; z += pathOffsetZ; }
	float side = HasNetworkFlag(kFlippedDiagonal) ? z + x : x - z;
	if (side < 0.0f) vector.y += x * firstPlane.x + z * firstPlane.y + firstPlane.z;
	else vector.y += x * secondPlane.x + z * secondPlane.y + secondPlane.z;
}
#pragma code_seg()
