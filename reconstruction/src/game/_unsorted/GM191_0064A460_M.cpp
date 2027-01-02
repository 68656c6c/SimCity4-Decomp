#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$0064A460")
void cSC4PowerLineOccupant::SetPosition(const cS3DVector3 *newPosition)
{
	position.x = newPosition->x;
	position.y = newPosition->y;
	position.z = newPosition->z;
	cellX = (int)(newPosition->x * 0.0625f);
	cellZ = (int)(newPosition->z * 0.0625f);
}
#pragma code_seg()
