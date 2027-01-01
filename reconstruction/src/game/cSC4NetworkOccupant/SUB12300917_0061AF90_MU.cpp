#include "cSC4NetworkOccupant.h"

// cS3DTransform::SetPosition() with the vector copied by subscript on both sides, as in 0056C990 and 00540AC0.
inline void SetPosition_0061AF90(cS3DTransform &transform, const cS3DVector3 &position)
{
	transform.position[0] = position[0];
	transform.position[1] = position[1];
	transform.position[2] = position[2];
	transform.changeFlags |= cS3DTransform::kTranslated;
	++transform.changeCount;
}

// The network piece puts its own model at its position and adds itself, as the only model instance, to the list.

#pragma code_seg(".text$0061AF90")
void cSC4NetworkOccupant::GetModelInstances(int32_t zoom, int32_t rotation, cIS3DModelInstance **models, int32_t capacity, int32_t *count)
{
	cS3DVector3 position;
	GetPosition(&position);
	*count = 0;
	SetPosition_0061AF90(transform, position);
	models[(*count)++] = this;
	AddRef();
}
#pragma code_seg()
