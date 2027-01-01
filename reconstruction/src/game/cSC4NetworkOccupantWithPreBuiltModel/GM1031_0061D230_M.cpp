#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061D230")
void cSC4NetworkOccupantWithPreBuiltModel::RecomputeShearTransform()
{
	cS3DVector3 position;
	GetPosition(&position);
	float height;
	if (HasNetworkFlag(kFlippedDiagonal)) {
		height = (corners[1].y + corners[3].y) * 0.5f - position.y;
		firstPlane.x = (corners[3].y - corners[0].y) * 0.0625f;
		firstPlane.y = (corners[1].y - corners[0].y) * 0.0625f;
		firstPlane.z = height;
		secondPlane.x = (corners[2].y - corners[1].y) * 0.0625f;
	} else {
		height = (corners[0].y + corners[2].y) * 0.5f - position.y;
		firstPlane.x = (corners[2].y - corners[1].y) * 0.0625f;
		firstPlane.y = (corners[1].y - corners[0].y) * 0.0625f;
		firstPlane.z = height;
		secondPlane.x = (corners[3].y - corners[0].y) * 0.0625f;
	}
	secondPlane.y = (corners[2].y - corners[3].y) * 0.0625f;
	secondPlane.z = height;
}
#pragma code_seg()
