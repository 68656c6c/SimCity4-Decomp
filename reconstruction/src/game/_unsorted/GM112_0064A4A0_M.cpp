#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$0064A4A0")
void cSC4PowerLineOccupant::GetBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner)
{
	minCorner->x = maxCorner->x = position.x;
	minCorner->y = maxCorner->y = position.y;
	minCorner->z = maxCorner->z = position.z;
}
#pragma code_seg()
