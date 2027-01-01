#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061D840")
cS3DVector3 cSC4NetworkOccupantWithPreBuiltModel::GetNormal(float x, float z) const
{
	cS3DVector3 center;
	GetCenter(&center);
	x -= center.x;
	z -= center.z;
	cS3DVector3 normal;
	float side;
	if (HasNetworkFlag(kFlippedDiagonal))
		side = x + z;
	else
		side = x - z;
	if (side < 0.0f) {
		normal.x = -firstPlane.x;
		normal.y = 1.0f;
		normal.z = -firstPlane.y;
		return normal;
	} else {
		normal.x = -secondPlane.x;
		normal.y = 1.0f;
		normal.z = -secondPlane.y;
		return normal;
	}
}
#pragma code_seg()
