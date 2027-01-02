#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$00649E60")
void cSC4PowerPoleOccupant::GetWorldBounds(cS3DBoundingBox &box)
{
	cS3DVector3 *corners = reinterpret_cast<cS3DVector3 *>(&box);   // a box is its two corners
	GetBoundingBox(corners, corners + 1);
}
#pragma code_seg()
