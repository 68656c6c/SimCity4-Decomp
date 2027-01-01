#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061D790")
float cSC4NetworkOccupantWithPreBuiltModel::GetAltitude(float x, float z) const
{
	cS3DVector3 center;
	GetCenter(&center);
	x -= center.x;
	z -= center.z;
	float side = HasNetworkFlag(kFlippedDiagonal) ? x + z : x - z;
	if (side < 0.0f)
		return x * firstPlane.x + z * firstPlane.y + firstPlane.z + center.y;
	return x * secondPlane.x + z * secondPlane.y + secondPlane.z + center.y;
}
#pragma code_seg()
