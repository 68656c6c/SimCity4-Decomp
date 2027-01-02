#include <math.h>
#include "cSC4MySim.h"

#pragma code_seg(".text$00424B80")
int32_t cSC4MySim::DistanceToOccupant(cISC4Occupant *occupant)
{
	cS3DVector3 position;
	occupant->GetPosition(&position);
	float dx = mResidencePosition.x - position.x, dz = mResidencePosition.z - position.z;
	return (int32_t)sqrt(dx * dx + dz * dz);
}
#pragma code_seg()
