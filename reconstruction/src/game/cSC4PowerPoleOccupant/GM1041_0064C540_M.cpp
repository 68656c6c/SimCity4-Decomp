#include "cISTETerrain.h"
#include "cSC4PowerPoleOccupant.h"

extern cISTETerrain *DAT_00b43cf4;

#pragma code_seg(".text$0064C540")
void cSC4PowerPoleOccupant::SetPosition(const cS3DVector3 *newPosition)
{
	position = *newPosition;
	SetModelPosition();
	float cellsPerUnit = 1.0f / DAT_00b43cf4->CellWidth();
	cellX = (int)(cellsPerUnit * newPosition->x);
	cellZ = (int)(cellsPerUnit * newPosition->z);
	float corners[4];
	DAT_00b43cf4->GetCellCornerAltitudes(cellX, cellZ, corners);
	baseHeight = corners[0];
	if (corners[1] < corners[0])
		baseHeight = corners[1];
	if (corners[2] < baseHeight)
		baseHeight = corners[2];
	if (corners[3] < baseHeight)
		baseHeight = corners[3];
	CreateFloor();
	CreateWalls();
	if (distressEffect)
	{
		cS3DTransform effectTransform;
		effectTransform.SetPosition(position);
		distressEffect->SetSourceTransform(effectTransform);
	}
}
#pragma code_seg()
