#include "cSC4PowerPoleOccupant.h"

// The power pole puts its own model at its position and adds itself, as the only model instance, to the list.
#pragma code_seg(".text$00649D00")
void cSC4PowerPoleOccupant::GetModelInstances(int32_t, int32_t, cIS3DModelInstance **models, int32_t, int32_t &count)
{
	cS3DVector3 ownPosition;
	GetPosition(&ownPosition);
	count = 0;
	// by subscript on both sides, as in 0056C990 and 00540AC0: with cS3DTransform::SetPosition() two stores change places
	transform.position[0] = ownPosition[0];
	transform.position[1] = ownPosition[1];
	transform.position[2] = ownPosition[2];
	transform.changeFlags |= cS3DTransform::kTranslated;
	++transform.changeCount;
	models[count++] = this;
	AddRef();
}
#pragma code_seg()
